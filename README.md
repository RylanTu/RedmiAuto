<h1 align="center">
  <img src="docs/assets/RedmiAuto.svg" width="43" height="43" align="absmiddle" alt=""> RedmiAuto
</h1>

<p align="center">
  按 <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> 在电脑与 Xbox 之间切换，电脑声音跟着画面走。
</p>

<p align="center">
  <a href="https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe"><strong>下载 Windows x64 版</strong></a>
  &nbsp; · &nbsp; <a href="#第一次使用">快速上手</a>
  &nbsp; · &nbsp; <a href="#声音跟随画面">声音跟随</a>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/latest">版本说明</a>
  &nbsp; · &nbsp; <a href="README.en.md">English</a>
</p>

<picture>
  <source media="(max-width: 560px)" srcset="docs/assets/RedmiAuto-Mobile-1080x1920-60.jpg">
  <img src="docs/assets/RedmiAuto-4K60.jpg" alt="电脑与 Xbox 共用一台 REDMI G Pro 27U 2026 显示器" width="100%">
</picture>

<p align="center">
  <strong>18 秒宣传片</strong>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/download/v1.0.0/RedmiAuto-4K60.mp4">下载 4K 横版</a>
  &nbsp; · &nbsp; <a href="https://github.com/RylanTu/RedmiAuto/releases/download/v1.0.0/RedmiAuto-Mobile-1080x1920-60.mp4">下载手机竖版</a>
  &nbsp; · &nbsp; 60 fps
</p>

RedmiAuto 在 Windows 托盘运行，通过局域网切换 **REDMI G Pro 27U 2026** 的输入源。电脑保持唤醒时，即使屏幕正在显示 Xbox，也能用键盘切回桌面。键盘上没有 Copilot 键？单击托盘图标，或在设置里换一个快捷键。

## 声音跟随画面

**v1.1 新增，默认开启。** 切到 Xbox 后，你仍然可以从电脑扬声器听到消息提醒。切回桌面，电脑声音就回到显示器。

| 画面 | 电脑声音从哪里播放 |
| --- | --- |
| 显示器显示电脑桌面 | 显示器扬声器 |
| 通过 RedmiAuto 切到 Xbox | 电脑内置扬声器 |
| 断开显示器或在 Windows 中停用外屏 | 电脑内置扬声器 |

「声音跟随画面」和「自动联动 Xbox」可以分别开关。程序保留你选择的耳机、USB 声卡和默认通信设备。单独指定了输出设备的应用会继续使用自己的设置。

**从 v1.0 升级**　右键托盘图标，选择「退出」。用新版替换原目录中的 `RedmiAuto.exe`，保留旁边的 `RedmiAuto.ini`，再打开程序即可沿用原设置。

## 第一次使用

1. **连接网络。** 电脑和显示器接入同一个可信局域网，在显示器的「设置 → 网络」里找到 IPv4 地址。
2. **配置接口。** 将 [RedmiAuto.exe](https://github.com/RylanTu/RedmiAuto/releases/latest/download/RedmiAuto.exe) 放在一个可写的固定文件夹里，双击打开。按实际接线选好两个不同的输入，再填入显示器 IP。只用快捷键时，Xbox IP 留空即可。
3. **保存并收起。** 程序会进入系统托盘，当前画面保持不变。按住 <kbd>Ctrl</kbd> 再按 <kbd>Copilot</kbd> 切到 Xbox，再按一次切回电脑。

<p align="center">
  <img width="48%" src="docs/assets/settings-light.png" alt="浅色界面，声音跟随开启，手动换源只需填写显示器 IP">
  &nbsp;
  <img width="48%" src="docs/assets/settings-dark.png" alt="深色界面，开启声音跟随、Xbox 自动联动和登录启动">
</p>

<p align="center"><sub>左图为手动换源，右图额外开启了 Xbox 联动和登录启动。界面随 Windows 切换主题，图中地址仅作示例。</sub></p>

## 日常操作

| 想做什么 | 操作 |
| --- | --- |
| 在两个输入之间切换 | <kbd>Ctrl</kbd> + <kbd>Copilot</kbd> 或单击托盘图标 |
| 指定画面来源 | 右键托盘图标，选择「切到电脑」或「切到 Xbox」 |
| 自动切换电脑声音 | 在「切换与启动」中开启「声音跟随画面」 |
| 换一个快捷键 | 打开「切换快捷键」，可选 Alt + Copilot、F9、F10、Scroll Lock、Pause、F13、F14，或禁用快捷键 |
| 更改设置 | 再次双击程序，或右键托盘图标选择「设置与状态」 |
| 重启后继续使用 | 勾选「登录时启动」并保存，下次登录 Windows 时自动收起到托盘 |

> [!TIP]
> 显示器返回的输入列表没有标明当前画面。RedmiAuto 会记住本次运行中上一次被接受的切换请求。如果用遥控器或其他软件换过输入，右键托盘图标指定一次目标，就能重新对齐切换方向。

## 可选的 Xbox 自动联动

**默认关闭。** 手动模式下，程序不在后台查询 Xbox。要启用联动，请填写 Xbox 的局域网 IPv4 地址，打开「自动联动 Xbox」并保存。此时电脑、显示器和 Xbox 需要能在局域网内相互通信。

开启后，程序先记录主机状态。Xbox 恢复在线并连续应答两次后，显示器切到 Xbox。连续六次收不到应答时，程序切回电脑。主机断网也会触发这一操作。

## 兼容性与排查

- **平台**　Windows 10 / 11 x64，原生 C++17 单文件程序，界面为简体中文。发布包未做代码签名，可从 [Releases](https://github.com/RylanTu/RedmiAuto/releases/latest) 获取 SHA-256 校验值。
- **显示器**　目标机型为 REDMI G Pro 27U 2026（XMI3009）。电脑可选 HDMI 1、HDMI 2、DP 或 USB-C，Xbox 可选 HDMI 1 或 HDMI 2。

<details>
<summary><strong>按快捷键没有反应</strong></summary>

设置窗口打开时，快捷键和联动会暂停。先点击「保存并收起」，再用托盘菜单指定目标。如果菜单有效，可以换成 F9 等按键。Copilot 组合依赖键盘发送 Win + Shift + F23，部分设备的映射会不同。

</details>

<details>
<summary><strong>显示器没有切换，或提示接口不匹配</strong></summary>

确认电脑和显示器均未休眠，检查路由器是否重新分配了 IP。显示器名称需包含 G Pro 27U 2026。程序会核对型号及四个接口的名称与编号，遇到不匹配时停止发送换源请求。请勿向公网开放显示器的遥控端口。

</details>

<details>
<summary><strong>配置保存在哪里？如何卸载？</strong></summary>

配置保存在程序旁的 <code>RedmiAuto.ini</code>，包含局域网地址，请勿上传。勾选「登录时启动」后，程序会写入当前用户的 Run 项 <code>RedmiAutoInput</code>。移动或卸载前，先取消勾选并保存，再从托盘退出。卸载时删除程序和配置文件即可。

</details>

## 从源码构建

在 Windows 上准备 PowerShell 7 和 x64 MinGW-w64，确保 `g++` 在 PATH 中。当前发布包使用 GCC 15.2.0 构建。

```powershell
git clone https://github.com/RylanTu/RedmiAuto.git
Set-Location RedmiAuto
./build.ps1
```

输出文件为 `dist/RedmiAuto.exe` 和 `dist/SHA256SUMS.txt`。查看 [通信原理与设计说明](docs/design.md) 或 [提交问题](https://github.com/RylanTu/RedmiAuto/issues)。

---

[MIT 许可证](LICENSE) · [RylanTu](https://github.com/RylanTu) · 感谢 [MonitorBar](https://github.com/Binaryify/MonitorBar) 与 [OpenXbox](https://openxbox.org/smartglass-documentation/simple_message/) 提供的协议资料。
