<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/hero-dark.png">
  <img alt="RedmiAuto · REDMI G Pro 27U 2026 · Ctrl + Copilot" src="docs/assets/hero-light.png" width="100%">
</picture>

<p align="center">
  <strong>Switch between PC and Xbox without reaching for the monitor remote.</strong>
</p>

<p align="center">
  <a href="https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe"><strong>Download for Windows x64</strong></a>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/latest">Release notes</a>
  &nbsp; · &nbsp; <a href="README.md">简体中文</a>
  &nbsp; · &nbsp; <a href="LICENSE">MIT</a>
</p>

**RedmiAuto** is a Windows tray utility for the **REDMI G Pro 27U 2026**. It selects monitor inputs over the local network. You can switch back to your PC while the monitor shows the Xbox, provided the PC is awake. No ADB, custom driver or monitor-side app is required.

## Quick start

1. Connect the PC and monitor to the same trusted LAN. Find the monitor’s IPv4 address under its network settings.
2. Save [RedmiAuto.exe](https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe) in a writable folder and open it. Choose two different inputs that match your cables. Enter the monitor address in **显示器 IP**. Leave **Xbox IP** blank for manual switching.
3. Click **保存并收起** to save and minimize to the tray. The current picture stays in place. Press <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> once for Xbox and again for PC.

<p align="center">
  <img width="48%" src="docs/assets/settings-light.png" alt="Light theme with HDMI 1 for PC and HDMI 2 for Xbox">
  &nbsp;
  <img width="48%" src="docs/assets/settings-dark.png" alt="Dark theme with the default shortcut and automatic switching off">
</p>

<p align="center"><sub>The interface is in Simplified Chinese and follows the Windows theme. Both IP fields start empty. The screenshots use sample addresses.</sub></p>

## Controls

| Action | Control |
| --- | --- |
| Toggle inputs | Press <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> or click the tray icon. |
| Select a specific input | Right-click the icon and choose **切到电脑** (PC) or **切到 Xbox**. |
| Change or disable the shortcut | Under **切换快捷键**, choose Alt + Copilot, F9, F10, Scroll Lock, Pause, F13, F14 or **禁用快捷键**. |
| Edit settings | Reopen the app or select **设置与状态** from the tray menu. |
| Start in the tray at sign-in | Turn on **登录时启动** and save. |

> [!TIP]
> The input list does not identify the active port. The app remembers the last accepted request in the current session. If you switch with the monitor remote, select the desired source once from the tray menu to restore the toggle order.

## Optional Xbox automation

**Off by default.** Manual mode sends no background Xbox queries. To opt in, enter the console’s LAN IPv4 address and enable **自动联动 Xbox**. The app first records the current state without changing inputs.

After an offline period, two consecutive discovery replies trigger the Xbox input. Six missed replies from a previously responsive console trigger the PC input. Loss of connectivity can look like a shutdown. Power settings and network isolation may affect the result.

## Compatibility and troubleshooting

- **Windows 10 / 11 x64.** Native C++17 portable executable. The binary is unsigned. SHA-256 checksums are available on the [release page](https://github.com/RylanTu/RedmiAuto/releases/latest).
- **REDMI G Pro 27U 2026 (XMI3009).** PC options are HDMI 1, HDMI 2, DP and USB-C. Xbox options are HDMI 1 and HDMI 2. The 2025 model and other displays are outside the current scope.
- **Hardware coverage.** The monitor name, all four inputs and Xbox discovery replies were read from real devices. End-to-end picture changes and Xbox power cycles have yet to be confirmed on hardware.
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

Independent community project. Not affiliated with Xiaomi, REDMI, Microsoft or Xbox.
