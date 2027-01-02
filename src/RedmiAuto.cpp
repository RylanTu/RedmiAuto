// REDMI G Pro 27U 2026 / Xbox. Windows x64, MinGW-w64, C++17.
// Remote API: github.com/Binaryify/MonitorBar/blob/main/internal/mitv/mitv.go
// Discovery: openxbox.org/smartglass-documentation/simple_message/
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <shellapi.h>
#include <winhttp.h>
#include <roapi.h>
#include <winstring.h>
// MinGW-w64 aliases boolean and BYTE. Omit the duplicate unused specialization.
#define ____FIReference_1_boolean_INTERFACE_DEFINED__
#include <windows.data.json.h>
#include <wrl/client.h>
#include <initializer_list>
#include <atomic>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <cstring>
#include <process.h>
#include <objidl.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <dbt.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>
using Microsoft::WRL::ComPtr;
using namespace ABI::Windows::Data::Json;
using Str = const wchar_t*;
static const int idList[] = {23, 24, 29, 30};
static Str inputs[] = {L"HDMI 1", L"HDMI 2", L"DP", L"USB-C"};
struct Binding {
    Str name;
    UINT key, mod;
};
static const Binding bindings[] = {{L"Ctrl + Copilot", VK_F23, MOD_CONTROL | MOD_WIN | MOD_SHIFT},
                                   {L"F9", VK_F9, 0},
                                   {L"F10", VK_F10, 0},
                                   {L"Scroll Lock", VK_SCROLL, 0},
                                   {L"Pause", VK_PAUSE, 0},
                                   {L"F13", VK_F13, 0},
                                   {L"F14", VK_F14, 0},
                                   {L"禁用快捷键", 0, 0},
                                   {L"Alt + Copilot", VK_F23, MOD_ALT | MOD_WIN | MOD_SHIFT}};
struct Settings {
    int pc = 0, game = 1, key = 0;
    wchar_t monitor[32] = L"", xbox[32] = L"";
    bool follow = false;
    bool sound = true;
};
static bool local(Str ip) {
    IN_ADDR a{};
    if (InetPtonW(AF_INET, ip, &a) != 1)
        return false;
    auto b = a.S_un.S_un_b;
    return b.s_b1 == 10 || (b.s_b1 == 192 && b.s_b2 == 168) || (b.s_b1 == 172 && (b.s_b2 & 240) == 16);
}
static bool valid(const Settings& c) {
    return c.pc >= 0 && c.pc < 4 && c.game >= 0 && c.game < 2 && c.game != c.pc && c.key >= 0 &&
           unsigned(c.key) < _countof(bindings) && local(c.monitor) &&
           ((!c.follow && !c.xbox[0]) || (local(c.xbox) && wcscmp(c.xbox, c.monitor)));
}
static wchar_t exe[MAX_PATH], ini[MAX_PATH + 32], cmd[MAX_PATH + 32];
static Str runKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", runName = L"RedmiAutoInput";
// The first six fields stay compatible with existing portable installations.
static bool load(Settings& s) {
    FILE* f = _wfopen(ini, L"rb");
    if (!f)
        return false;
    unsigned char data[257] = {};
    size_t n = fread(data, 1, 256, f);
    fclose(f);
    if (!n || n >= 256)
        return false;
    char* p = (char*)data;
    if (!memcmp(p, "\xEF\xBB\xBF", 3))
        p += 3;
    wchar_t line[7][32] = {};
    for (auto& l : line) {
        size_t len = strcspn(p, "\r\n");
        if (len >= 32)
            return false;
        for (size_t j = 0; j < len; j++)
            l[j] = (unsigned char)p[j];
        p += len;
        if (*p == '\r')
            p++;
        if (*p == '\n')
            p++;
    }
    for (int i = 0; i < 6; i++)
        if ((i < 3 || i == 5) && (wcslen(line[i]) != 1 || !iswdigit(line[i][0])))
            return false;
    Settings t;
    t.pc = line[0][0] - 48;
    t.game = line[1][0] - 48;
    t.key = line[2][0] - 48;
    wcscpy(t.monitor, line[3]);
    wcscpy(t.xbox, line[4]);
    t.follow = line[5][0] == '1';
    if (line[6][0] && wcscmp(line[6], L"0") && wcscmp(line[6], L"1"))
        return false;
    t.sound = line[6][0] != '0';
    if (!valid(t))
        return false;
    s = t;
    return true;
}
static bool save(const Settings& s) {
    wchar_t temp[MAX_PATH + 40];
    swprintf(temp, _countof(temp), L"%ls.tmp", ini);
    FILE* f = _wfopen(temp, L"wb");
    if (!f)
        return false;
    bool ok = fprintf(f, "%d\r\n%d\r\n%d\r\n%ls\r\n%ls\r\n%d\r\n%d\r\n", s.pc, s.game, s.key, s.monitor,
                      s.xbox, s.follow, s.sound) > 0;
    if (fclose(f) != 0)
        ok = false;
    if (ok && MoveFileExW(temp, ini, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileW(temp);
    return false;
}
static bool loginEnabled() {
    wchar_t v[MAX_PATH + 32] = {};
    DWORD n = sizeof v;
    return RegGetValueW(HKEY_CURRENT_USER, runKey, runName, RRF_RT_REG_SZ, nullptr, v, &n) ==
               ERROR_SUCCESS &&
           !_wcsicmp(v, cmd);
}
static bool loginSet(bool on) {
    if (on == loginEnabled())
        return true;
    if (!on)
        return RegDeleteKeyValueW(HKEY_CURRENT_USER, runKey, runName) == ERROR_SUCCESS;
    return RegSetKeyValueW(HKEY_CURRENT_USER, runKey, runName, REG_SZ, cmd,
                           (wcslen(cmd) + 1) * sizeof(wchar_t)) == ERROR_SUCCESS;
}

// Only used by the on-demand HTTP worker. The tray loop never blocks on HTTP.
struct Hs {
    HSTRING h = nullptr;
    Hs() = default;
    explicit Hs(Str s) {
        WindowsCreateString(s, (UINT32)wcslen(s), &h);
    }
    ~Hs() {
        WindowsDeleteString(h);
    }
    Str str() const {
        return WindowsGetStringRawBuffer(h, nullptr);
    }
};
struct Http {
    HINTERNET h;
    ~Http() {
        if (h)
            WinHttpCloseHandle(h);
    }
};
static bool token(Str src, Str value, bool partial = false) {
    wchar_t tmp[256];
    int i = 0;
    for (; *src; src++) {
        if (iswspace(*src) || *src == '-')
            continue;
        if (i >= 255)
            return false;
        tmp[i++] = towlower(*src);
    }
    tmp[i] = 0;
    return partial ? wcsstr(tmp, value) != nullptr : wcscmp(tmp, value) == 0;
}
static bool checkBody(IJsonValueStatics* factory, Str text, int step) {
    ComPtr<IJsonObject> obj, d;
    ComPtr<IJsonValue> root;
    if (FAILED(factory->Parse(Hs(text).h, &root)) || FAILED(root->GetObject(&obj)))
        return false;
    Hs msg;
    if (FAILED(obj->GetNamedString(Hs(L"msg").h, &msg.h)) || wcscmp(msg.str(), L"success"))
        return false;
    ComPtr<IJsonValue> status;
    HRESULT hr = obj->GetNamedValue(Hs(L"status").h, &status);
    if (SUCCEEDED(hr)) {
        double num;
        if (FAILED(status->GetNumber(&num)) || num != 0)
            return false;
    }
    if (step == 2)
        return true;
    if (FAILED(obj->GetNamedObject(Hs(L"data").h, &d)))
        return false;
    if (step == 0) {
        Hs name;
        return SUCCEEDED(d->GetNamedString(Hs(L"devicename").h, &name.h)) &&
               token(name.str(), L"gpro27u2026", true);
    }
    ComPtr<IJsonArray> ports;
    if (FAILED(d->GetNamedArray(Hs(L"sourceList").h, &ports)))
        return false;
    unsigned mask = 0;
    for (unsigned i = 0; i < 32; i++) {
        ComPtr<IJsonObject> item;
        if (FAILED(ports->GetObjectAt(i, &item)))
            return mask == 15;
        double id;
        Hs name;
        if (FAILED(item->GetNamedNumber(Hs(L"sourceId").h, &id)) ||
            FAILED(item->GetNamedString(Hs(L"sourceName").h, &name.h)))
            return false;
        Str names[] = {L"hdmi1", L"hdmi2", L"dp", L"usbc"};
        for (int j = 0; j < 4; j++)
            if (id == idList[j]) {
                if (mask & (1u << j))
                    return false;
                if (!token(name.str(), names[j]) &&
                    !(j == 2 && (token(name.str(), L"dvi") || token(name.str(), L"displayport"))))
                    return false;
                mask |= 1u << j;
            }
    }
    return false;
}
static bool get(HINTERNET h, Str path, IJsonValueStatics* parser, int step) {
    Http r{WinHttpOpenRequest(h, L"GET", path, nullptr, WINHTTP_NO_REFERER,
                              WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_REFRESH)};
    DWORD flags = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_AUTHENTICATION;
    if (!r.h || !WinHttpSetOption(r.h, WINHTTP_OPTION_DISABLE_FEATURE, &flags, sizeof flags) ||
        !WinHttpSendRequest(r.h, nullptr, 0, nullptr, 0, 0, 0) || !WinHttpReceiveResponse(r.h, nullptr))
        return false;
    DWORD status = 0, n = sizeof status;
    if (!WinHttpQueryHeaders(r.h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr,
                             &status, &n, nullptr) ||
        status != 200)
        return false;
    char raw[65536];
    DWORD bytes = 0;
    do {
        if (bytes >= sizeof raw || !WinHttpReadData(r.h, raw + bytes, sizeof(raw) - bytes, &n))
            return false;
        bytes += n;
    } while (n);
    if (!bytes || memchr(raw, 0, bytes))
        return false;
    wchar_t text[65537];
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, raw, bytes, text, 65536);
    if (!len)
        return false;
    text[len] = 0;
    return checkBody(parser, text, step);
}
// Validate the display and its complete port map before sending a source selection.
static int control(Str ip, int slot) {
    if (!local(ip) || slot < 0 || slot > 3)
        return 1;
    ComPtr<IJsonValueStatics> parser;
    if (FAILED(RoGetActivationFactory(Hs(L"Windows.Data.Json.JsonValue").h, __uuidof(IJsonValueStatics),
                                      (void**)parser.GetAddressOf())))
        return 2;
    Http session{WinHttpOpen(L"RedmiAuto/1.0", WINHTTP_ACCESS_TYPE_NO_PROXY, nullptr, nullptr, 0)};
    if (!session.h || !WinHttpSetTimeouts(session.h, 2000, 2500, 3500, 3500))
        return 3;
    Http h{WinHttpConnect(session.h, ip, 6095, 0)};
    if (!h.h || !get(h.h, L"/request?action=isalive", parser.Get(), 0))
        return 4;
    if (!get(h.h, L"/controller?action=getsources", parser.Get(), 1))
        return 5;

    wchar_t path[80];
    swprintf(path, 80, L"/controller?action=changesource2&sourceid=%d", idList[slot]);
    return get(h.h, path, parser.Get(), 2) ? 0 : 6;
}
static int command(Str ip, int slot) {
    if (FAILED(RoInitialize(RO_INIT_MULTITHREADED)))
        return 2;
    int code = control(ip, slot);
    RoUninitialize();
    return code;
}

// Live tray state. One nonblocking connected socket, one timer, no polling thread.
// Observe returns -1 until a state change is confirmed. 0 selects PC, 1 selects Xbox.
// A manual choice stays in effect until the next transition.
struct Follow {
    int active = -1, selected = -1, hits = 0, misses = 0;
    int observe(int v) {
        if (v < 0) {
            hits = misses = 0;
            return -1;
        }
        if (v) {
            misses = 0;
            if (hits < 2)
                hits++;
        } else {
            hits = 0;
            if (misses < 6)
                misses++;
        }
        if ((hits < 2 && misses < 6) || v == active)
            return -1;
        bool first = active < 0;
        active = v;
        return first || selected == v ? -1 : v;
    }
    UINT delay() const {
        if (hits == 1 && active != 1)
            return 600;
        if (misses && misses < 6 && active != 0)
            return 1500;
        return 3000;
    }
};
static const unsigned char discovery[] = {0xdd, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 2};
static bool reply(const unsigned char* b, int n) {
    return n >= 16 && b[0] == 221 && b[1] == 1 && b[2] * 256 + b[3] == n - 6 && b[10] == 0 &&
           b[11] == 1 && b[12] * 256 + b[13] + 14 < n;
}
enum {
    Tip = WM_APP + 1,
    Read = WM_APP + 2,
    Done = WM_APP + 3,
    SoundDone = WM_APP + 5,
    Tick = 1,
    SoundTick = 2,
    Go = 101,
    Key = 103
};
static Settings cfg;
static Follow state;
static HWND win, pc, game, hot, monitor, xbox, follow, login, sound;
static HINSTANCE instance;

static HICON image;

static SOCKET sock = INVALID_SOCKET;
static bool socketsReady = false;
static NOTIFYICONDATAW tray{};
static UINT taskbar;
static bool enabled = false, visibleIcon = false, pending = false, busy = false;
static int toXbox = 0, scale = 96;
static wchar_t lastTip[128]{};
namespace audio {
enum Result { Ready, Missing, Error, Other, Inactive };
// Windows provides active desktop paths even when the monitor keeps HDMI connected.
static int desktop() {
    DISPLAYCONFIG_PATH_INFO paths[32];
    DISPLAYCONFIG_MODE_INFO modes[128];
    UINT32 np = _countof(paths), nm = _countof(modes);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &np, paths, &nm, modes, nullptr))
        return -1;
    bool incomplete = false;
    for (UINT32 i = 0; i < np; ++i) {
        const auto& target = paths[i].targetInfo;
        DISPLAYCONFIG_TARGET_DEVICE_NAME name{};
        name.header = {DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME, sizeof name, target.adapterId,
                       target.id};
        if (DisplayConfigGetDeviceInfo(&name.header)) {
            incomplete = true;
            continue;
        }
        constexpr wchar_t path[] = L"\\\\?\\DISPLAY#XMI3009#";
        if (!_wcsnicmp(name.monitorDevicePath, path, _countof(path) - 1))
            return 1;
    }
    return incomplete ? -1 : 0;
}

// Only SetDefaultEndpoint is used from the Windows PolicyConfig COM interface.
// Keep the ten preceding vtable slots. This interface is outside the public SDK.
struct Policy : IUnknown {
    virtual void GetMixFormat() = 0;
    virtual void GetDeviceFormat() = 0;
    virtual void ResetDeviceFormat() = 0;
    virtual void SetDeviceFormat() = 0;
    virtual void GetProcessingPeriod() = 0;
    virtual void SetProcessingPeriod() = 0;
    virtual void GetShareMode() = 0;
    virtual void SetShareMode() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void SetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(LPCWSTR, ERole) = 0;
};
constexpr CLSID client = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
constexpr IID policyId = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
struct Property {
    PROPVARIANT v{};
    Property(IPropertyStore* store, REFPROPERTYKEY key) {
        store->GetValue(key, &v);
    }
    ~Property() {
        PropVariantClear(&v);
    }
    Str text() const {
        return v.vt == VT_LPWSTR && v.pwszVal ? v.pwszVal : L"";
    }
};
enum Endpoint { External, Internal, Unmanaged };
static Endpoint identify(IMMDevice* dev) {
    ComPtr<IPropertyStore> store;
    if (FAILED(dev->OpenPropertyStore(STGM_READ, &store)))
        return Unmanaged;
    Property form(store.Get(), PKEY_AudioEndpoint_FormFactor);
    if (form.v.vt != VT_UI4)
        return Unmanaged;
    if (form.v.ulVal == DigitalAudioDisplayDevice) {
        Property name(store.Get(), PKEY_Device_FriendlyName);
        if (token(name.text(), L"mimonitor", true) || token(name.text(), L"gpro27u", true))
            return External;
    } else if (form.v.ulVal == Speakers) {
        Property bus(store.Get(), PKEY_Device_EnumeratorName);
        if (!_wcsicmp(bus.text(), L"INTELAUDIO") || !_wcsicmp(bus.text(), L"HDAUDIO"))
            return Internal;
    }
    return Unmanaged;
}
struct DeviceId {
    LPWSTR id = nullptr;
    ~DeviceId() {
        CoTaskMemFree(id);
    }
    bool matches(Str value) const {
        return id && !_wcsicmp(id, value);
    }
};
static std::atomic<unsigned> revision{};
static Result route(bool xboxSelected, unsigned expected) {
    int active = xboxSelected ? 0 : desktop();
    if (active < 0)
        return Error;
    ComPtr<IMMDeviceEnumerator> devices;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&devices))))
        return Error;
    const Endpoint target = active ? External : Internal;
    const Result done = active || xboxSelected ? Ready : Inactive;
    // On login and after most display events the right output is already selected.
    // Avoid a full endpoint scan and PolicyConfig activation in that case.
    ComPtr<IMMDevice> current;
    if (FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &current)))
        return Error;
    const Endpoint initial = identify(current.Get());
    if (initial == Unmanaged)
        return Other;
    if (initial == target) {
        ComPtr<IMMDevice> media;
        DeviceId first, second;
        if (SUCCEEDED(devices->GetDefaultAudioEndpoint(eRender, eMultimedia, &media)) &&
            SUCCEEDED(current->GetId(&first.id)) && SUCCEEDED(media->GetId(&second.id)) && second.id &&
            first.matches(second.id))
            return done;
    }
    ComPtr<IMMDeviceCollection> list;
    UINT count = 0;
    if (FAILED(devices->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &list)) ||
        FAILED(list->GetCount(&count)))
        return Error;
    DeviceId ids[2];
    unsigned found[2]{};
    for (UINT i = 0; i < count; ++i) {
        ComPtr<IMMDevice> d;
        if (FAILED(list->Item(i, &d)))
            continue;
        auto kind = identify(d.Get());
        if (kind != Unmanaged && ++found[kind] == 1)
            d->GetId(&ids[kind].id);
    }
    if (found[target] != 1 || !ids[target].id)
        return Missing;
    ComPtr<Policy> policy;
    for (auto role : {eConsole, eMultimedia}) {
        ComPtr<IMMDevice> current;
        DeviceId previous;
        if (FAILED(devices->GetDefaultAudioEndpoint(eRender, role, &current)) ||
            FAILED(current->GetId(&previous.id)) || !previous.id)
            return Error;
        if (ids[target].matches(previous.id))
            continue;
        // Leave third-party defaults such as headphones and USB DACs alone.
        if (!ids[1 - target].matches(previous.id) || found[1 - target] != 1)
            return Other;
        if (!policy && FAILED(CoCreateInstance(client, nullptr, CLSCTX_INPROC_SERVER, policyId,
                                               (void**)policy.GetAddressOf())))
            return Error;
        if (revision != expected)
            return Other;
        if (FAILED(policy->SetDefaultEndpoint(ids[target].id, role)))
            return Error;
    }
    return done;
}
static bool running, queued, waiting, failed, suspended;
static unsigned attempts;
static HDEVNOTIFY notifications[2];
static void cancel() {
    ++revision;
    KillTimer(win, SoundTick);
    waiting = queued = false;
}
static void watch(bool on) {
    cancel();
    const GUID interfaces[] = {
        DEVINTERFACE_AUDIO_RENDER,
        {0xe6f07b5f, 0xee97, 0x4a90, {0xb0, 0x76, 0x33, 0xf5, 0x7b, 0xf4, 0xea, 0xa7}}}; // monitor
    for (unsigned i = 0; i < _countof(interfaces); ++i) {
        if (notifications[i])
            UnregisterDeviceNotification(notifications[i]);
        notifications[i] = nullptr;
        if (on) {
            DEV_BROADCAST_DEVICEINTERFACE_W filter{};
            filter.dbcc_size = sizeof filter;
            filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
            filter.dbcc_classguid = interfaces[i];
            notifications[i] = RegisterDeviceNotificationW(win, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);
        }
    }
}
static void schedule(UINT delay, unsigned retries = 1) {
    if (!enabled || !cfg.sound || suspended || busy)
        return;
    cancel();
    attempts = retries;
    waiting = SetTimer(win, SoundTick, delay, nullptr) != 0;
}
struct Job {
    HWND window;
    bool toConsole;
    unsigned serial;
};
static Job job;
static unsigned __stdcall run(void*) {
    auto task = job;
    Result result = Error;
    if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        result = route(task.toConsole, task.serial);
        CoUninitialize();
    }
    PostMessageW(task.window, SoundDone, result, task.serial);
    return 0;
}
static void launch() {
    if (!waiting || !enabled || busy || suspended || !cfg.sound)
        return;
    KillTimer(win, SoundTick);
    waiting = false;
    if (running) {
        queued = true;
        return;
    }
    job = {win, state.selected == 1, revision.load()};
    auto thread = _beginthreadex(nullptr, 0, run, nullptr, 0, nullptr);
    if (thread) {
        running = true;
        CloseHandle((HANDLE)thread);
    } else {
        failed = true;
    }
}
static void complete(WPARAM result, LPARAM serial) {
    running = false;
    if (queued) {
        schedule(20, attempts);
        return;
    }
    if ((unsigned)serial != revision || !enabled || !cfg.sound)
        return;
    failed = !attempts && (result == Error || result == Missing);
    if (attempts &&
        (result == Missing || result == Error || (result == Inactive && state.selected == 0)))
        schedule(attempts > 1 ? 1100 : 2400, attempts - 1);
}
} // namespace audio

static void update(int status) {
    wchar_t tip[128];
    Str st = !cfg.follow        ? L"手动切换"
             : status < 0       ? L"网络异常"
             : state.active < 0 ? L"确认中"
             : state.active     ? L"在线"
                                : L"无响应";
    swprintf(tip, 128, L"REDMI  ·  Xbox %ls%ls%ls", st,
             state.selected < 0 ? L""
             : state.selected   ? L"  ·  上次请求 Xbox"
                                : L"  ·  上次请求电脑",
             cfg.sound && audio::failed ? L"  ·  声音切换失败" : L"");
    if (visibleIcon && !wcscmp(lastTip, tip))
        return;
    wcscpy(lastTip, tip);
    wcscpy(tray.szTip, tip);
    tray.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    visibleIcon = Shell_NotifyIconW(visibleIcon ? NIM_MODIFY : NIM_ADD, &tray) != FALSE;
}
static unsigned __stdcall worker(void*) {
    int result = command(cfg.monitor, toXbox ? cfg.game : cfg.pc);
    PostMessageW(win, Done, result, 0);
    return 0;
}
static void request(int dest) {
    if (!enabled || busy)
        return;
    audio::cancel();
    toXbox = dest;
    busy = true;
    uintptr_t t = _beginthreadex(nullptr, 0, worker, nullptr, 0, nullptr);
    if (t)
        CloseHandle((HANDLE)t);
    else
        PostMessageW(win, Done, 3, 0);
}
static void observed(int value) {
    if (busy)
        return;
    int dest = state.observe(value);
    update(value);
    if (dest >= 0)
        request(dest);
}
static void drop() {
    pending = false;
    if (sock != INVALID_SOCKET) {
        closesocket(sock);
        sock = INVALID_SOCKET;
    }
}
static bool connectXbox() {
    if (!socketsReady) {
        WSADATA ws;
        if (WSAStartup(MAKEWORD(2, 2), &ws))
            return false;
        socketsReady = true;
    }
    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(5050);
    if (InetPtonW(AF_INET, cfg.xbox, &dest.sin_addr) != 1)
        return false;
    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    return sock != INVALID_SOCKET && connect(sock, (sockaddr*)&dest, sizeof dest) == 0;
}
static void receive() {
    unsigned char buf[2048];
    int n = recv(sock, (char*)buf, sizeof buf, 0);
    if (n < 0) {
        if (WSAGetLastError() == WSAEWOULDBLOCK)
            return;
        drop();
        observed(-1);
        return;
    }
    if (!pending)
        return;
    pending = false;
    observed(reply(buf, n) ? 1 : -1);
}
static void tick() {
    if (!enabled || !cfg.follow)
        return;
    if (pending) {
        pending = false;
        observed(0);
    }
    if (sock == INVALID_SOCKET && (!connectXbox() || WSAAsyncSelect(sock, win, Read, FD_READ) != 0)) {
        drop();
        observed(-1);
        SetTimer(win, Tick, 5000, nullptr);
        return;
    }
    if (send(sock, (const char*)discovery, sizeof discovery, 0) != (int)sizeof discovery) {
        drop();
        observed(-1);
        SetTimer(win, Tick, 5000, nullptr);
        return;
    }
    pending = true;
    SetTimer(win, Tick, state.delay(), nullptr);
}
static void onReply(WPARAM w, LPARAM l) {
    if (sock == INVALID_SOCKET || sock != w || !enabled)
        return;
    if (WSAGETSELECTERROR(l)) {
        drop();
        observed(-1);
        return;
    }
    receive();
    if (!pending)
        SetTimer(win, Tick, state.delay(), nullptr);
}
static void stop() {
    enabled = false;
    audio::watch(false);
    KillTimer(win, Tick);
    UnregisterHotKey(win, 71);
    drop();
    if (socketsReady) {
        WSACleanup();
        socketsReady = false;
    }
    if (visibleIcon) {
        Shell_NotifyIconW(NIM_DELETE, &tray);
        visibleIcon = false;
    }
    state = Follow{};
}
static bool bindKey(int i, int id) {
    auto k = bindings[i];
    return !k.key || RegisterHotKey(win, id, k.mod | MOD_NOREPEAT, k.key);
}
static int px(int n) {
    return MulDiv(n, scale, 96);
}
static int indexOf(HWND h) {
    return (int)SendMessageW(h, CB_GETCURSEL, 0, 0);
}
static bool checked(HWND h) {
    return SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

namespace ui {
using namespace Gdiplus;
using C = DWORD;
constexpr int width = 548, height = 718;
static C page, surface, ink, subtle, border, rule, field, hover, edge, accent, link, knob, muted;
static bool dark = false, hc = false;
static ULONG_PTR tokenG = 0;
static HFONT body, small, heading, headline, latin, product;
static HBRUSH inputBrush = nullptr, listBrush = nullptr;
static HWND hovered = nullptr, apply = nullptr;
static wchar_t notice[140] = {};
static COLORREF rgb(C c) {
    return RGB(c >> 16, (c >> 8) & 255, c & 255);
}
static C fromSys(int i) {
    return rgb(GetSysColor(i));
}
static Color col(C c, int a = 255) {
    return Color(a, c >> 16, (c >> 8) & 255, c & 255);
}
static void scheme(int mode = -1) {
    DWORD light = 1, len = sizeof light;
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &len);
    HIGHCONTRASTW cont{};
    cont.cbSize = sizeof cont;
    hc = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof cont, &cont, 0) &&
         (cont.dwFlags & HCF_HIGHCONTRASTON);
    dark = mode < 0 ? !light : mode != 0;
    if (hc)
        dark = GetRValue(GetSysColor(COLOR_WINDOW)) < 128;
    page = dark ? 0x17181c : 0xf4f5f8;
    surface = dark ? 0x232429 : 0xffffff;
    ink = dark ? 0xf4f5f8 : 0x181b23;
    subtle = dark ? 0xaeb2bc : 0x626976;
    border = dark ? 0x34353c : 0xe2e4ea;
    rule = dark ? 0x37383e : 0xe8eaf0;
    field = dark ? 0x303137 : 0xf6f7fa;
    edge = dark ? 0x45474e : 0xdfe2e8;
    hover = dark ? 0x3b3d46 : 0xedeff5;
    accent = dark ? 0x2176ed : 0x0865d7;
    link = dark ? 0x7eb5ff : 0x1365c6;
    knob = dark ? 0x535660 : 0xb6bbc5;
    muted = dark ? 0x878e9c : 0x777f8b;
    if (hc) {
        page = surface = field = fromSys(COLOR_WINDOW);
        ink = subtle = link = rule = border = edge = knob = fromSys(COLOR_WINDOWTEXT);
        accent = fromSys(COLOR_HIGHLIGHT);
        hover = field;
    }
    BOOL d = dark;
    DwmSetWindowAttribute(win, 20, &d, sizeof d);
    COLORREF cap = rgb(page);
    DwmSetWindowAttribute(win, 35, &cap, sizeof cap);
    if (inputBrush)
        DeleteObject(inputBrush);
    if (listBrush)
        DeleteObject(listBrush);
    inputBrush = CreateSolidBrush(rgb(field));
    listBrush = CreateSolidBrush(rgb(surface));
}
static HFONT face(int size, int weight = 400, Str family = L"Microsoft YaHei UI") {
    return CreateFontW(-px(size), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, family);
}
static void setup() {
    GdiplusStartupInput opt;
    opt.SuppressExternalCodecs = TRUE;
    GdiplusStartup(&tokenG, &opt, nullptr);
    scheme();
    body = face(14);
    small = face(12);
    heading = face(14, 600);
    headline = face(27, 700);
    latin = face(15, 400, L"Segoe UI");
    product = face(15, 500, L"Segoe UI");
}
static void cleanup() {
    for (auto obj : {body, small, heading, headline, latin, product})
        if (obj)
            DeleteObject(obj);
    body = small = heading = headline = latin = product = nullptr;
    if (inputBrush)
        DeleteObject(inputBrush);
    if (listBrush)
        DeleteObject(listBrush);
    inputBrush = listBrush = nullptr;
    if (tokenG)
        GdiplusShutdown(tokenG);
    tokenG = 0;
    hovered = apply = nullptr;
    notice[0] = 0;
}
static void roundPath(GraphicsPath& p, float x, float y, float w, float h, float r) {
    float s = r * 2;
    p.AddArc(x, y, s, s, 180, 90);
    p.AddArc(x + w - s, y, s, s, 270, 90);
    p.AddArc(x + w - s, y + h - s, s, s, 0, 90);
    p.AddArc(x, y + h - s, s, s, 90, 90);
    p.CloseFigure();
}
static void box(Graphics& g, float x, float y, float w, float h, float rad, C color, C outline = 0,
                int alpha = 255) {
    GraphicsPath p;
    roundPath(p, x, y, w, h, rad);
    SolidBrush b(col(color, alpha));
    g.FillPath(&b, &p);
    if (outline) {
        Pen pen(col(outline), .85f);
        g.DrawPath(&pen, &p);
    }
}
static void disk(Graphics& g, float x, float y, float r, C c, int a = 255) {
    SolidBrush b(col(c, a));
    g.FillEllipse(&b, x - r, y - r, 2 * r, 2 * r);
}
static void stroke(Graphics& g, float x, float y, float a, float b, C c, float thick = 1.55f) {
    Pen p(col(c), thick);
    p.SetLineCap(LineCapRound, LineCapRound, DashCapFlat);
    g.DrawLine(&p, x, y, a, b);
}
static void label(HDC dc, Str s, int x, int y, int w, int h, HFONT f, C c, int pos = DT_LEFT) {
    RECT r{px(x), px(y), px(x + w), px(y + h)};
    auto prev = SelectObject(dc, f);
    SetTextColor(dc, rgb(c));
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, s, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS | pos);
    SelectObject(dc, prev);
}
static void renderQuality(Graphics& g) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    float s = scale / 96.f;
    g.ScaleTransform(s, s);
}
// Original monitor, screen wallpaper and gamepad, all in device-independent coordinates.
static void equipment(Graphics& g) {
    auto old = g.Save();
    g.TranslateTransform(344.f, 8.f);
    for (int i = 0; i < 12; i++) {
        SolidBrush brush(col(0x070f22, dark ? 10 : 4));
        g.FillEllipse(&brush, 15 + i * 3.f, 89 + i * .23f, 157.f - 6 * i, 9.f - i * .5f);
    }
    box(g, 65, 68, 14, 22, 1, 0x626979);
    box(g, 66, 70, 12, 20, 1, 0xa6aebc);
    box(g, 47, 89, 50, 3.4f, 1.7f, 0x939bad);
    stroke(g, 49, 89.4f, 95, 89.4f, 0xd4d9e3, .9f);
    box(g, 6, 2, 132, 77, 5, 0x101521, 0x697283);
    GraphicsPath screen;
    roundPath(screen, 9, 5, 126, 70, 2.7f);
    g.SetClip(&screen);
    LinearGradientBrush bg(PointF(10, 5), PointF(111, 83), col(0x0d2b70), col(0x2a94fa));
    g.FillPath(&bg, &screen);
    for (int i = 0; i < 6; i++) {
        static C a[] = {0x606ef6, 0x1e6bff, 0x98f1ff, 0x1d8eff, 0x3e5ffa, 0xaca0ff};
        static C b[] = {0x3625b1, 0x102cbd, 0x2368fd, 0x0a299c, 0x151466, 0x4839cb};
        float k = i * 8.f;
        GraphicsPath curve;
        curve.AddBezier(-4.f, 27.f + k * 1.5f, 44.f, 64.f + k, 79.f, -28.f + k, 146.f, 8.f + k);
        curve.AddLine(146.f, 8.f + k, 146.f, 115.f);
        curve.AddLine(146.f, 115.f, -4.f, 115.f);
        curve.CloseFigure();
        LinearGradientBrush brush(PointF(44, 29 + k), PointF(58, 55 + k), col(a[i]), col(b[i]));
        brush.SetWrapMode(WrapModeTileFlipXY);
        g.FillPath(&brush, &curve);
    }
    g.ResetClip();
    stroke(g, 68, 77, 76, 77, 0xc2c9d5, .8f);
    auto t = g.Save();
    g.TranslateTransform(103.f, 52.f);
    GraphicsPath pad;
    pad.AddBezier(1, 34, 2, 19, 6, 2, 15, 2);
    pad.AddBezier(15, 2, 21, 2, 22, 5, 31, 5);
    pad.AddBezier(31, 5, 40, 5, 41, 2, 47, 2);
    pad.AddBezier(47, 2, 56, 2, 60, 19, 61, 34);
    pad.AddBezier(61, 34, 62, 46, 54, 46, 49, 39);
    pad.AddLine(49, 39, 42, 31);
    pad.AddBezier(42, 31, 35, 30, 27, 30, 20, 31);
    pad.AddLine(20, 31, 13, 39);
    pad.AddBezier(13, 39, 8, 46, 0, 46, 1, 34);
    pad.CloseFigure();
    GraphicsPath shade;
    shade.AddPath(&pad, FALSE);
    SolidBrush sb(col(0x050814, 65));
    g.TranslateTransform(0.f, 1.6f);
    g.FillPath(&sb, &shade);
    g.TranslateTransform(0.f, -1.6f);
    LinearGradientBrush white(PointF(29, 3), PointF(29, 44), col(0xffffff), col(0xbec8db));
    g.FillPath(&white, &pad);
    Pen outline(col(0x949eb1), .8f);
    g.DrawPath(&outline, &pad);
    for (PointF p : {PointF(15, 14), PointF(38, 23)}) {
        disk(g, p.X, p.Y, 5.5f, 0xa2aabb);
        disk(g, p.X, p.Y, 4.6f, 0x171d2a);
        disk(g, p.X, p.Y - .5f, 3, 0x343944);
    }
    stroke(g, 20, 24, 26, 24, 0x333c49, 2.6f);
    stroke(g, 23, 21, 23, 27, 0x333c49, 2.6f);
    disk(g, 31, 11, 2.8f, 0x39404c);
    stroke(g, 30, 10, 32, 12, 0xffffff, .8f);
    stroke(g, 32, 10, 30, 12, 0xffffff, .8f);
    disk(g, 47, 10, 1.95f, 0xeaa211);
    disk(g, 51, 14, 1.95f, 0xe5514d);
    disk(g, 47, 18, 1.95f, 0x25964a);
    disk(g, 43, 14, 1.95f, 0x317bef);
    g.Restore(t);
    g.Restore(old);
}
static void glyph(Graphics& g, int kind, float x, float y) {
    auto old = g.Save();
    g.TranslateTransform(x, y);
    Pen p(col(link), 1.55f);
    p.SetLineCap(LineCapRound, LineCapRound, DashCapFlat);
    if (kind == 0) {
        GraphicsPath path;
        roundPath(path, 2, 3, 18, 13, 2.2f);
        g.DrawPath(&p, &path);
        stroke(g, 11, 16, 11, 19, link);
        stroke(g, 7, 19, 15, 19, link);
    } else if (kind == 1) {
        GraphicsPath pad;
        pad.AddBezier(1, 15, 2, 5, 4, 4, 8, 5);
        pad.AddBezier(8, 5, 9, 5, 11, 6, 14, 5);
        pad.AddBezier(14, 5, 18, 4, 20, 5, 21, 15);
        pad.AddBezier(21, 15, 21, 20, 18, 19, 15, 15);
        pad.AddLine(15, 15, 7, 15);
        pad.AddBezier(7, 15, 4, 19, 1, 20, 1, 15);
        g.DrawPath(&p, &pad);
        stroke(g, 5, 10, 9, 10, link);
        stroke(g, 7, 8, 7, 12, link);
        disk(g, 14, 11, 1, link);
        disk(g, 17, 9, 1, link);
    } else if (kind == 2) {
        GraphicsPath path;
        roundPath(path, 1, 4, 20, 14, 2.6f);
        g.DrawPath(&p, &path);
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 2; j++)
                disk(g, 5 + i * 3.f, 8 + j * 3.f, .85f, link);
        stroke(g, 7, 14, 15, 14, link);
    } else if (kind == 3) {
        g.DrawArc(&p, 3, 3, 16, 16, 190, 140);
        g.DrawArc(&p, 3, 3, 16, 16, 10, 140);
        stroke(g, 18, 3, 18, 7, link);
        stroke(g, 18, 7, 14, 7, link);
        stroke(g, 4, 19, 4, 15, link);
        stroke(g, 4, 15, 8, 15, link);
    } else if (kind == 5) {
        Point speaker[] = {{2, 8}, {6, 8}, {11, 4}, {11, 18}, {6, 14}, {2, 14}};
        g.DrawPolygon(&p, speaker, _countof(speaker));
        g.DrawArc(&p, 7, 6, 10, 10, -46, 92);
        g.DrawArc(&p, 3, 2, 18, 18, -43, 86);
    } else {
        g.DrawArc(&p, 3, 3, 16, 16, -56, 292);
        stroke(g, 11, 1.5f, 11, 10, link, 1.9f);
    }
    g.Restore(old);
}

struct Frame {
    HDC out, dc;
    HBITMAP bmp;
    HGDIOBJ prev;
    int w, h;
    Frame(HWND hw, HDC target) : out(target) {
        RECT r;
        GetClientRect(hw, &r);
        w = r.right;
        h = r.bottom;
        dc = CreateCompatibleDC(out);
        bmp = CreateCompatibleBitmap(out, w, h);
        prev = SelectObject(dc, bmp);
    }
    ~Frame() {
        BitBlt(out, 0, 0, w, h, dc, 0, 0, SRCCOPY);
        SelectObject(dc, prev);
        DeleteObject(bmp);
        DeleteDC(dc);
    }
};
static void card(Graphics& g, int y, int h) {
    if (!hc)
        box(g, 24, y + 1.5f, 500, h, 13, 0x101829, 0, dark ? 38 : 9);
    box(g, 24, y, 500, h, 13, surface, border);
}
static void paintPage(HWND hw, HDC out) {
    if (!body)
        return;
    Frame canvas(hw, out);
    HDC dc = canvas.dc;
    {
        Graphics g(dc);
        renderQuality(g);
        g.Clear(col(page));
        equipment(g);
        card(g, 135, 104);
        card(g, 282, 236);
        card(g, 562, 89);
        for (int y : {187, 336, 400, 466})
            stroke(g, 42, y, 506, y, rule, .8f);
        for (int i = 0; i < 3; i++)
            glyph(g, i, 42, (i == 0 ? 150 : i == 1 ? 202 : 298));
        for (int i = 0; i < 2; i++) {
            int x = 42 + i * 241;
            HWND e = i ? xbox : monitor;
            bool focus = e == GetFocus();
            box(g, x, 599, 223, 36, 7, field, focus ? link : edge);
            if (focus)
                stroke(g, x + 6, 634, x + 217, 634, link, 1.7f);
        }
    }
    label(dc, L"信号源切换", 26, 20, 307, 44, headline, ink);
    label(dc, L"REDMI G Pro 27U 2026", 28, 62, 296, 26, product, subtle);
    label(dc, L"设备输入", 27, 102, 250, 26, heading, ink);
    label(dc, L"电脑", 78, 135, 190, 52, body, ink);
    label(dc, L"Xbox", 78, 187, 190, 52, latin, ink);
    label(dc, L"切换与启动", 27, 249, 250, 26, heading, ink);
    label(dc, L"切换快捷键", 78, 282, 158, 54, body, ink);
    label(dc, L"网络地址", 27, 528, 250, 26, heading, ink);
    label(dc, L"显示器 IP", 43, 569, 214, 27, body, ink);
    label(dc, L"Xbox IP", 284, 569, 214, 27, body, ink);
    if (notice[0])
        label(dc, notice, 27, 665, 314, 37, small, link);
    else
        label(dc, L"保存设置不会立即切换画面", 27, 665, 300, 37, small, subtle);
}
static void status(Str s) {
    wcsncpy(notice, s, 139);
    notice[139] = 0;
    RECT r{0, px(654), px(351), px(710)};
    InvalidateRect(win, &r, FALSE);
}
static void paintWidget(HWND h, HDC out) {
    Frame buffer(h, out);
    auto dc = buffer.dc;
    int id = GetDlgCtrlID(h);
    bool hoverNow = hovered == h;
    bool primary = id == Go, btn = primary, sw = id == 15 || id == 16 || id == 17;
    bool focus = GetFocus() == h;
    bool down = btn && (SendMessageW(h, BM_GETSTATE, 0, 0) & BST_PUSHED);
    bool on = sw && checked(h);
    bool live = IsWindowEnabled(h);
    int w = MulDiv(buffer.w, 96, scale), hh = MulDiv(buffer.h, 96, scale);
    int k = sw || btn ? -1 : indexOf(h);
    {
        Graphics g(dc);
        renderQuality(g);
        g.Clear(col(primary ? page : surface));
        if (sw) {
            glyph(g, id == 15 ? 3 : id == 17 ? 5 : 4, 2, hh / 2 - 11);
            float at = hh / 2.f;
            C fill = on ? accent : (hoverNow ? (dark ? 0x727782 : 0x9ba4b0) : knob);
            box(g, 422, at - 11, 42, 22, 11, fill);
            disk(g, on ? 453 : 433, at + .7f, 8.7f, 0x000000, 37);
            disk(g, on ? 453 : 433, at, 8.6f,
                 hc ? fromSys(on ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOW) : 0xffffff);
            if (focus) {
                GraphicsPath path;
                roundPath(path, 419, at - 14, 48, 28, 14);
                Pen p(col(link), 1.5f);
                g.DrawPath(&p, &path);
            }
        } else {
            C fill = primary    ? (down       ? 0x074eaa
                                   : hoverNow ? 0x177deb
                                              : accent)
                     : down     ? edge
                     : hoverNow ? hover
                                : field;
            if (hc)
                fill = primary ? accent : field;
            if (primary && focus) {
                GraphicsPath p;
                roundPath(p, .9f, .9f, w - 1.8f, hh - 1.8f, 10);
                Pen b(col(link), 1.5f);
                g.DrawPath(&b, &p);
            }
            float inset = primary ? 3 : 1;
            box(g, inset, inset, w - 2 * inset, hh - 2 * inset, primary ? 9 : 7, fill,
                primary ? 0
                : focus ? link
                        : edge);
            if (!btn) {
                float mid = hh * .5f;
                stroke(g, w - 24, mid - 2, w - 20, mid + 2, subtle);
                stroke(g, w - 20, mid + 2, w - 16, mid - 2, subtle);
            }
        }
    }
    if (sw) {
        wchar_t title[64]{};
        GetWindowTextW(h, title, _countof(title));
        label(dc, title, 38, id == 16 ? 0 : 8, 350, id == 16 ? hh : 23, body, ink);
        if (id == 17)
            label(dc, L"显示电脑画面时用显示器扬声器，其他时候用电脑扬声器", 38, 31, 373, 23, small,
                  subtle);
        if (id == 15)
            label(dc, L"开机时切到 Xbox，关机后切回电脑", 38, 31, 335, 23, small, subtle);
    } else if (btn) {
        wchar_t s[64] = {};
        GetWindowTextW(h, s, 64);
        label(dc, s, 0, down ? 1 : 0, w, hh, primary ? heading : body,
              primary ? (hc ? fromSys(COLOR_HIGHLIGHTTEXT) : 0xffffff)
              : live  ? link
                      : muted,
              DT_CENTER);
    } else if (k >= 0) {
        Str s = id == Key ? bindings[k].name : inputs[k];
        label(dc, s, 13, 0, w - 43, hh, (id == Key && k == 7) ? body : latin, ink);
    }
}
static LRESULT CALLBACK widget(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR kind) {
    bool edit = kind == 2;
    if (edit && GetFocus() != h && (m == WM_PAINT || m == WM_PRINTCLIENT)) {
        PAINTSTRUCT paint{};
        HDC dc = m == WM_PAINT ? BeginPaint(h, &paint) : (HDC)w;
        RECT rc;
        GetClientRect(h, &rc);
        FillRect(dc, &rc, inputBrush);
        wchar_t text[32] = {};
        GetWindowTextW(h, text, _countof(text));
        if (text[0])
            label(dc, text, 0, 0, 201, 21, latin, ink);
        else
            label(dc, h == xbox ? L"仅自动联动时需要" : L"局域网 IPv4 地址", 0, 0, 201, 21, body,
                  subtle);
        if (m == WM_PAINT)
            EndPaint(h, &paint);
        return 0;
    }
    if (!edit && (m == WM_PAINT || m == WM_PRINTCLIENT)) {
        PAINTSTRUCT paint{};
        HDC dc = m == WM_PAINT ? BeginPaint(h, &paint) : (HDC)w;
        paintWidget(h, dc);
        if (m == WM_PAINT)
            EndPaint(h, &paint);
        return 0;
    }
    if (!edit && m == WM_ERASEBKGND)
        return 1;
    if (!edit && m == WM_MOUSEMOVE && hovered != h) {
        hovered = h;
        TRACKMOUSEEVENT e{sizeof e, TME_LEAVE, h, 0};
        TrackMouseEvent(&e);
        InvalidateRect(h, nullptr, FALSE);
    }
    if (m == WM_MOUSELEAVE) {
        if (hovered == h)
            hovered = nullptr;
        InvalidateRect(h, nullptr, FALSE);
    }
    if (m == WM_NCDESTROY) {
        RemoveWindowSubclass(h, widget, 1);
        return DefSubclassProc(h, m, w, l);
    }
    LRESULT r = DefSubclassProc(h, m, w, l);
    switch (m) {
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
            if (edit)
                InvalidateRect(win, nullptr, FALSE);
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_ENABLE:
        case WM_SETTEXT:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_KEYUP:
        case WM_KEYDOWN:
        case BM_SETCHECK:
        case BM_SETSTATE:
        case CB_SETCURSEL:
            if (!edit && IsWindow(h))
                InvalidateRect(h, nullptr, FALSE);
            break;
    }
    return r;
}
static HWND child(Str cls, Str s, int x, int y, int w, int h, DWORD style, int id, int kind = 0) {
    HWND c = CreateWindowExW(0, cls, s, WS_VISIBLE | WS_CHILD | WS_TABSTOP | style, px(x), px(y),
                             px(x + w) - px(x), px(y + h) - px(y), win, (HMENU)(INT_PTR)id, instance,
                             nullptr);
    SendMessageW(c, WM_SETFONT, (WPARAM)(kind == 2 ? latin : body), FALSE);
    SetWindowSubclass(c, widget, 1, kind);
    return c;
}
static HWND combo(int x, int y, int width, int id, int index, int count) {
    auto c = child(L"COMBOBOX", L"", x, y, width, 325, CBS_DROPDOWNLIST | WS_VSCROLL, id, 1);
    SendMessageW(c, CB_SETITEMHEIGHT, (WPARAM)-1, px(30));
    for (int i = 0; i < count; i++)
        SendMessageW(c, CB_ADDSTRING, 0, (LPARAM)(id == Key ? bindings[i].name : inputs[i]));
    SendMessageW(c, CB_SETCURSEL, index, 0);
    int ht;
    RECT r{};
    GetWindowRect(c, &r);
    ht = r.bottom - r.top;
    SetWindowPos(c, nullptr, px(x), px(y + 18) - ht / 2, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
    return c;
}
static void clear() {
    if (!body)
        return;
    while (HWND item = GetWindow(win, GW_CHILD))
        DestroyWindow(item);
    cleanup();
}
static void populate(const Settings& c, bool run) {
    setup();
    pc = combo(318, 143, 190, 11, c.pc, 4);
    game = combo(318, 195, 190, 12, c.game, 2);
    hot = combo(318, 291, 190, Key, c.key, _countof(bindings));
    sound = child(L"BUTTON", L"声音跟随画面", 40, 337, 471, 62, BS_AUTOCHECKBOX, 17);
    follow = child(L"BUTTON", L"自动联动 Xbox", 40, 401, 471, 64, BS_AUTOCHECKBOX, 15);
    login = child(L"BUTTON", L"登录时启动", 40, 467, 471, 50, BS_AUTOCHECKBOX, 16);
    SendMessageW(sound, BM_SETCHECK, c.sound, 0);
    SendMessageW(follow, BM_SETCHECK, c.follow, 0);
    SendMessageW(login, BM_SETCHECK, run, 0);
    monitor = child(L"EDIT", c.monitor, 53, 607, 201, 21, ES_AUTOHSCROLL, 13, 2);
    xbox = child(L"EDIT", c.xbox, 294, 607, 201, 21, ES_AUTOHSCROLL, 14, 2);
    for (HWND h : {monitor, xbox})
        SendMessageW(h, EM_SETLIMITTEXT, 15, 0);
    apply = child(L"BUTTON", L"保存并收起", 360, 661, 167, 45, BS_DEFPUSHBUTTON, Go);
}
} // namespace ui
static bool editing = false;
static int savedSelection = -1;
static void panel(Str message = nullptr) {
    if (busy)
        return;
    if (enabled) {
        editing = true;
        savedSelection = state.selected;
    }
    stop();
    if (!ui::body)
        ui::populate(cfg, loginEnabled());
    if (message)
        ui::status(message);
    ShowWindow(win, SW_SHOWNORMAL);
    SetForegroundWindow(win);
    InvalidateRect(win, nullptr, TRUE);
}
static void start(bool write) {

    Settings c = cfg;
    if (write) {
        c.pc = indexOf(pc);
        c.game = indexOf(game);
        c.key = indexOf(hot);
        GetWindowTextW(monitor, c.monitor, 32);
        GetWindowTextW(xbox, c.xbox, 32);
        c.follow = checked(follow);
        c.sound = checked(sound);
        if (c.pc == c.game) {
            ui::status(L"电脑和 Xbox 需要选择不同的输入接口。");
            SetFocus(game);
            return;
        }
        if (!local(c.monitor)) {
            ui::status(L"请输入显示器的局域网 IPv4 地址。");
            SetFocus(monitor);
            return;
        }
        if (!valid(c)) {
            ui::status(L"请核对 Xbox 地址，关闭联动时可留空。");
            SetFocus(xbox);
            return;
        }
    }
    if (!bindKey(c.key, 71)) {
        panel(L"快捷键已被占用，请选择其他组合。");
        return;
    }
    if (write && (!save(c) || !loginSet(checked(login)))) {
        UnregisterHotKey(win, 71);
        ui::status(L"保存设置失败，请检查目录或登录启动项权限。");
        return;
    }
    cfg = c;
    enabled = true;
    if (editing)
        state.selected = savedSelection;
    update(1);
    if (!visibleIcon) {
        panel(L"无法创建托盘图标，请稍后重试。");
        return;
    }
    editing = false;
    ShowWindow(win, SW_HIDE);
    ui::clear();
    if (cfg.sound) {
        audio::watch(true);
        audio::schedule(180, 2);
    }
    if (cfg.follow)
        tick();
}

static void menu() {
    POINT pt;
    GetCursorPos(&pt);
    HMENU h = CreatePopupMenu();
    UINT f = busy ? MF_GRAYED : MF_STRING;
    AppendMenuW(h, f, 1, L"切到电脑");
    AppendMenuW(h, f, 2, L"切到 Xbox");
    AppendMenuW(h, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(h, f, 3, L"设置与状态");
    AppendMenuW(h, MF_STRING, 4, L"退出");
    SetForegroundWindow(win);
    int option = TrackPopupMenu(h, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, win, nullptr);
    DestroyMenu(h);
    PostMessageW(win, WM_NULL, 0, 0);
    if (option == 1 || option == 2)
        request(option - 1);
    if (option == 3)
        panel();
    if (option == 4)
        DestroyWindow(win);
}
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (taskbar && m == taskbar && enabled) {
        visibleIcon = false;
        update(1);
        return 0;
    }
    switch (m) {
        case WM_APP + 4:
            if (!busy)
                panel();
            return 0;
        case WM_CLOSE:
            if (editing && !enabled) {
                start(false);
                return 0;
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            ui::paintPage(h, dc);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
            if (ui::body) {
                ui::scheme();
                RedrawWindow(h, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            }
            break;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            bool edit = m == WM_CTLCOLOREDIT;
            SetTextColor((HDC)w, ui::rgb(ui::ink));
            SetBkColor((HDC)w, ui::rgb(edit ? ui::field : ui::surface));
            return (LRESULT)(edit ? ui::inputBrush : ui::listBrush);
        }
        case WM_COMMAND:
            if (enabled)
                return 0;
            if (LOWORD(w) == Go && HIWORD(w) == BN_CLICKED) {
                start(true);
                return 0;
            }
            if (HIWORD(w) == CBN_SELCHANGE || HIWORD(w) == CBN_CLOSEUP)
                InvalidateRect((HWND)l, nullptr, FALSE);
            if (HIWORD(w) == BN_CLICKED || HIWORD(w) == EN_CHANGE || HIWORD(w) == CBN_SELCHANGE)
                ui::status(L"");
            if (LOWORD(w) == IDCANCEL && !l)
                PostMessageW(h, WM_CLOSE, 0, 0);
            if (LOWORD(w) == IDOK && !l)
                start(true);
            return 0;
        case WM_HOTKEY:
            if (w == 71 && enabled)
                request(state.selected == 1 ? 0 : 1);
            return 0;
        case WM_TIMER:
            if (w == Tick)
                tick();
            if (w == SoundTick)
                audio::launch();
            return 0;
        case WM_DISPLAYCHANGE:
            audio::schedule(480);
            return 0;
        case WM_DEVICECHANGE:
            if (w == DBT_DEVICEARRIVAL || w == DBT_DEVICEREMOVECOMPLETE)
                audio::schedule(480);
            return TRUE;
        case SoundDone:
            audio::complete(w, l);
            if (enabled)
                update(1);
            return 0;
        case Read:
            onReply(w, l);
            return 0;
        case Done:
            busy = false;
            if (!w) {
                state.selected = toXbox;
                audio::schedule(40, 2);
                update(1);
            } else {
                tray.uFlags = NIF_INFO;
                tray.dwInfoFlags = NIIF_WARNING;
                wcscpy(tray.szInfoTitle, L"REDMI 联动");
                wcscpy(tray.szInfo, w == 5 ? L"信号源列表不匹配，已停止。"
                                           : L"未确认换源，请检查显示器地址、网络和电源。");
                Shell_NotifyIconW(NIM_MODIFY, &tray);
            }
            return 0;
        case Tip:
            if (enabled && l == WM_LBUTTONUP)
                request(state.selected == 1 ? 0 : 1);
            if (enabled && l == WM_RBUTTONUP)
                menu();
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_APMSUSPEND) {
                audio::suspended = true;
                audio::cancel();
                KillTimer(h, Tick);
                drop();
            }
            if (w == PBT_APMRESUMEAUTOMATIC) {
                audio::suspended = false;
                audio::schedule(1000, 2);
            }
            if (w == PBT_APMRESUMEAUTOMATIC && enabled && cfg.follow) {
                drop();
                state.hits = state.misses = 0;
                SetTimer(h, Tick, 2500, nullptr);
            }
            return TRUE;
        case WM_DESTROY:
            stop();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static HICON makeIcon() {
    DWORD pix[1024] = {};
    BYTE mask[128] = {};
    for (int y = 3; y < 31; y++)
        for (int x = 0; x < 32; x++) {
            bool arrow = (x >= 5 && x <= 26 && ((y >= 9 && y <= 11) || (y >= 18 && y <= 20))) ||
                         (x >= 20 && x <= 26 && abs(y - x + 16) <= 1) ||
                         (x >= 5 && x <= 11 && abs(y - x - 14) <= 1);
            if (y < 26 || (y >= 28 && x >= 9 && x <= 22))
                pix[(31 - y) * 32 + x] = arrow ? 0xffffffff : 0xff146dda;
        }
    return CreateIcon(instance, 32, 32, 1, 32, mask, (BYTE*)pix);
}
int WINAPI wWinMain(HINSTANCE app, HINSTANCE, LPWSTR args, int) {
    instance = app;
    if (!GetModuleFileNameW(nullptr, exe, MAX_PATH) || wcslen(exe) >= MAX_PATH - 1)
        return 1;
    wcscpy(ini, exe);
    wcscpy(wcsrchr(ini, L'\\') + 1, L"RedmiAuto.ini");
    swprintf(cmd, _countof(cmd), L"\"%ls\" --tray", exe);
    bool loaded = load(cfg);
    HANDLE mutex = CreateMutexW(nullptr, TRUE, L"Local\\RedmiAutoInput_v2");
    if (!mutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND current = FindWindowW(L"RedmiAutoNative", L"RedmiAuto");
        if (current && wcscmp(args, L"--tray")) {
            DWORD pid = 0;
            GetWindowThreadProcessId(current, &pid);
            AllowSetForegroundWindow(pid);
            PostMessageW(current, WM_APP + 4, 0, 0);
        }
        if (mutex)
            CloseHandle(mutex);
        return 0;
    }
    SetProcessDPIAware();
    scale = GetDpiForSystem();
    RECT area{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &area, 0);
    int room = area.bottom - area.top - GetSystemMetrics(SM_CYCAPTION) -
               2 * GetSystemMetrics(SM_CYFIXEDFRAME) - 16;
    if (px(ui::height) > room && room > 0)
        scale = room * 96 / ui::height;
    image = makeIcon();
    WNDCLASSW cl{};
    cl.hInstance = instance;
    cl.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cl.hIcon = image;
    cl.lpfnWndProc = proc;
    cl.lpszClassName = L"RedmiAutoNative";
    if (!RegisterClassW(&cl))
        return 3;
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN;
    RECT r{0, 0, px(ui::width), px(ui::height)};
    AdjustWindowRect(&r, style, FALSE);
    int width = r.right - r.left, height = r.bottom - r.top;
    win = CreateWindowW(cl.lpszClassName, L"RedmiAuto", style, (area.left + area.right - width) / 2,
                        (area.top + area.bottom - height) / 2, width, height, nullptr, nullptr,
                        instance, nullptr);
    if (!win)
        return 4;
    taskbar = RegisterWindowMessageW(L"TaskbarCreated");
    tray.cbSize = sizeof tray;
    tray.uID = 1;
    tray.hWnd = win;
    tray.hIcon = image;
    tray.uCallbackMessage = Tip;
    if (loaded && !wcscmp(args, L"--tray"))
        start(false);
    else
        panel();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!enabled && IsDialogMessageW(win, &msg))
            continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    ui::cleanup();
    DestroyIcon(image);
    CloseHandle(mutex);
    return 0;
}
