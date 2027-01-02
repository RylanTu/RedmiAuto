# 设计与通信

[返回首页](../README.md) · [源代码](../src/RedmiAuto.cpp)

## 用户操作

把手动换源放在快捷键和托盘菜单里，设置窗口只负责保存偏好。打开窗口后暂停快捷键和自动联动。保存时保留当前画面，从托盘进入设置后也可以关窗放弃修改。

界面分为设备输入、切换与启动、网络地址三组。每组左侧标明对象，右侧放可调整的控件。电脑和 Xbox 的输入必须不同。关闭自动联动时，Xbox 地址可以留空。

程序使用 Win32 控件与 GDI+ 绘制图标，跟随系统深浅色设置。设计参考 [Apple Human Interface Guidelines · Settings](https://developer.apple.com/design/human-interface-guidelines/settings) 和 [Microsoft · Guidelines for app settings](https://learn.microsoft.com/en-us/windows/apps/design/app-settings/guidelines-for-app-settings)。README 的封面根据 GitHub 主题变化，窗口预览使用示例地址。

## 换源流程

```mermaid
flowchart LR
    A[快捷键或托盘] --> B[核对显示器名称]
    X[Xbox 状态变化] -. 可选 .-> B
    B --> C[核对四个接口]
    C --> D[发送目标编号]
    D --> E[记录已接受的请求]
```

显示器端使用本地 HTTP 遥控服务。程序仅接受私有 IPv4 地址，直接连接 TCP 6095，不使用系统代理，不跟随重定向。

| 顺序 | GET 路径 | 处理 |
| --- | --- | --- |
| 1 | `/request?action=isalive` | 检查设备名是否包含 G Pro 27U 2026 |
| 2 | `/controller?action=getsources` | 将设备返回的输入名称与编号逐项核对 |
| 3 | `/controller?action=changesource2&sourceid=N` | 提交用户指定或自动联动选择的目标 |

| 输入 | HDMI 1 | HDMI 2 | DP | USB-C |
| --- | ---: | ---: | ---: | ---: |
| 编号 | 23 | 24 | 29 | 30 |

部分固件会把 29 标成 DVI。程序也接受 DP 和 DisplayPort。设备返回成功表示接受了命令，无法据此确认画面已显示、目标已接线或信号已锁定。

接口参考 [MonitorBar 的局域网遥控实现](https://github.com/Binaryify/MonitorBar/blob/b7552244a49fd9462316bc4919c25b955a20a9c7/internal/mitv/mitv.go)。

## 声音跟随画面

「声音跟随画面」默认开启，可独立于 Xbox 联动使用。启动、收起设置、换源成功、显示配置改变、设备插拔和唤醒时，程序合并短时间内的通知，按需检查一次。音频设备还在初始化时，最多再检查两次。空闲时没有音频轮询或常驻音频工作线程。

- **判断画面**　用 [QueryDisplayConfig](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-querydisplayconfig) 检查 Windows 当前启用的显示路径，识别 XMI3009。显示器接受 Xbox 指令后，优先使用内置扬声器，直到在程序中切回电脑。这样即使显卡仍保持 HDMI 连接，电脑声音也能正常播放。
- **选择设备**　通过 Windows Core Audio 识别 Mi Monitor 或 G Pro 27U 显示音频，以及 INTELAUDIO 或 HDAUDIO 上的内置扬声器。默认输出已经匹配时跳过设备列表枚举。多个同类设备无法区分时保留现状。
- **切换输出**　使用 Windows 的非公开 PolicyConfig 接口设置普通和多媒体播放角色，保留通信设备、录音设备及各应用的独立设置。未确认换源成功时不触发切换。若接口调用失败，可在托盘图标提示中查看。

显示器的输入列表不提供当前选中项。如果用遥控器换源且 Windows 显示路径保持不变，在托盘菜单中重新指定一次目标即可同步。

## Xbox 联动

程序只向用户指定的 Xbox 地址发送 SmartGlass 发现请求，使用 UDP 5050。它不会扫描网段、唤醒主机、登录微软账号或发送关机命令。关闭联动时不创建这个轮询套接字。

- **初次启动**　先建立基准。第一次确认在线或无响应时，不切换输入。
- **稳定状态**　通常每 3 秒发一次请求。首次发现 Xbox 返回响应后，约 0.6 秒再确认一次。
- **从在线转为无响应**　首个超时后缩短复查间隔，连续六次无响应才切回电脑。显式网络错误会清除连续计数。
- **手动优先**　在 Xbox 的状态再次改变以前，不反复覆盖用户的选择。

协议参考 [OpenXbox · Discovery Packet](https://openxbox.org/smartglass-documentation/simple_message/)。

## 本地数据

`RedmiAuto.ini` 与可执行文件位于同一目录，依次保存电脑输入索引、Xbox 输入索引、快捷键索引、显示器地址、Xbox 地址、Xbox 联动开关和声音跟随开关。旧版六行配置直接沿用，声音跟随默认开启。这里的索引是界面选项的序号，与上面的遥控编号不同。请勿在 Issue 中上传实际配置。

开启登录启动时，仅写入当前用户的 `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`，值名为 `RedmiAutoInput`。启动参数为 `--tray`。关闭选项时只移除指向当前程序的记录。

## 提交问题

请附上显示器具体年份、固件版本、Windows 版本、两条线的接口和复现步骤。注明手动指定输入、使用快捷键或自动联动中哪一种遇到了问题。截图请遮住 IP 地址、设备名称中的个人信息和序列号。
