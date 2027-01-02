<h1 align="center">
  <img src="docs/assets/RedmiAuto.svg" width="43" height="43" align="absmiddle" alt=""> RedmiAuto
</h1>

<p align="center">
  Press <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> to switch between PC and Xbox. PC audio follows the picture.
</p>

<p align="center">
  <a href="https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe"><strong>Download for Windows x64</strong></a>
  &nbsp; · &nbsp; <a href="#quick-start">Quick start</a>
  &nbsp; · &nbsp; <a href="#audio-follows-the-picture">Audio</a>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/latest">Release notes</a>
  &nbsp; · &nbsp; <a href="README.md">简体中文</a>
</p>

<picture>
  <source media="(max-width: 560px)" srcset="docs/assets/RedmiAuto-Mobile-1080x1920-60.jpg">
  <img src="docs/assets/RedmiAuto-4K60.jpg" alt="A PC and an Xbox sharing a REDMI G Pro 27U 2026 monitor" width="100%">
</picture>

<p align="center">
  <strong>18-second film</strong>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/download/v1.0.0/RedmiAuto-4K60.mp4">Download 4K landscape</a>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/download/v1.0.0/RedmiAuto-Mobile-1080x1920-60.mp4">Download mobile portrait</a>
  &nbsp; · &nbsp; 60 fps
</p>

RedmiAuto runs in the Windows system tray and switches inputs on the **REDMI G Pro 27U 2026** over your local network. As long as the PC stays awake, the shortcut works even while the monitor shows Xbox. If your keyboard has no Copilot key, click the tray icon or choose another shortcut in settings.

## Audio follows the picture

**New in v1.1 and on by default.** Switch to Xbox and you can still hear notifications through your PC speakers. Return to the desktop and the monitor plays PC audio again.

| Display state | PC audio output |
| --- | --- |
| The monitor shows your desktop | Monitor speakers |
| You switch to Xbox with RedmiAuto | Built-in PC speakers |
| You disconnect the monitor or disable it in Windows | Built-in PC speakers |

**声音跟随画面** works independently of Xbox automation. The app leaves headphones, USB audio devices and the default communications device alone. Apps with their own output selection keep that setting.

**Upgrading from v1.0?** Select **退出** from the tray menu. Replace `RedmiAuto.exe` in its original folder, keep `RedmiAuto.ini` beside it and reopen the app to reuse your settings.

## Quick start

1. Connect the PC and monitor to the same trusted LAN. Find the monitor’s IPv4 address under its network settings.
2. Save [RedmiAuto.exe](https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe) in a writable folder and open it. Choose two different inputs that match your cables. Enter the monitor address in **显示器 IP**. Leave **Xbox IP** blank for manual switching.
3. Click **保存并收起** to save and minimize to the tray. The current picture stays in place. Press <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> once for Xbox and again for PC.

<p align="center">
  <img width="48%" src="docs/assets/settings-light.png" alt="Light theme with audio routing on and only the monitor address filled in">
  &nbsp;
  <img width="48%" src="docs/assets/settings-dark.png" alt="Dark theme with audio routing, Xbox automation and sign-in startup enabled">
</p>

<p align="center"><sub>Manual switching on the left. Xbox automation and sign-in startup enabled on the right. The Simplified Chinese UI follows the Windows theme. Addresses are examples.</sub></p>

## Controls

| Action | Control |
| --- | --- |
| Toggle inputs | Press <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> or click the tray icon. |
| Select a specific input | Right-click the icon and choose **切到电脑** (PC) or **切到 Xbox**. |
| Route PC audio automatically | Turn on **声音跟随画面** under **切换与启动**. |
| Change or disable the shortcut | Under **切换快捷键**, choose Alt + Copilot, F9, F10, Scroll Lock, Pause, F13, F14 or **禁用快捷键**. |
| Edit settings | Reopen the app or select **设置与状态** from the tray menu. |
| Start in the tray at sign-in | Turn on **登录时启动** and save. |

> [!TIP]
> The input list does not identify the active port. The app remembers the last accepted request in the current session. If you switch with the monitor remote, select the desired source once from the tray menu to restore the toggle order.

## Optional Xbox automation

**Off by default.** Manual mode sends no background Xbox queries. To opt in, enter the console’s LAN IPv4 address and enable **自动联动 Xbox**. The app first records the current state without changing inputs.

After an offline period, two consecutive discovery replies trigger the Xbox input. Six missed replies from a previously responsive console trigger the PC input. A network outage can also trigger a switch back to the PC.

## Compatibility and troubleshooting

- **Windows 10 / 11 x64.** Native C++17 portable executable. The binary is unsigned. SHA-256 checksums are available on the [release page](https://github.com/RylanTu/RedmiAuto/releases/latest).
- **REDMI G Pro 27U 2026 (XMI3009).** PC options are HDMI 1, HDMI 2, DP and USB-C. Xbox options are HDMI 1 and HDMI 2.
- **Shortcut unavailable?** Save and close settings first. Try the tray menu, then another key. Copilot shortcuts expect the keyboard to emit Win + Shift + F23.
- **No switch?** Check that the monitor is awake, its address is current, and its name contains G Pro 27U 2026. The app checks the model and four port mappings before switching. Keep the remote control port off the public internet.
- **Uninstall.** Disable sign-in startup, save and exit from the tray. Delete the executable and the adjacent `RedmiAuto.ini`. The file contains LAN addresses and should stay private.

## Build

Use PowerShell 7 on Windows with x64 MinGW-w64 on PATH. The release uses GCC 15.2.0.

```powershell
git clone https://github.com/RylanTu/RedmiAuto.git
Set-Location RedmiAuto
./build.ps1
```

The build produces `dist/RedmiAuto.exe` and `dist/SHA256SUMS.txt`. See the [implementation notes in Chinese](docs/design.md) or [open an issue](https://github.com/RylanTu/RedmiAuto/issues).

---

[MIT](LICENSE) · [RylanTu](https://github.com/RylanTu) · Protocol references from [MonitorBar](https://github.com/Binaryify/MonitorBar) and [OpenXbox](https://openxbox.org/smartglass-documentation/simple_message/).
