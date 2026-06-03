# Inkboard User Guide / Inkboard 用户指南

Inkboard is firmware for the Xteink X4. It is based on the CrossPoint/crosspet reader and system foundation, with selected Biscuit apps and a DeskCard mode added.

Inkboard 是 Xteink X4 固件，基于 CrossPoint/crosspet 的阅读器和系统基础，并加入了部分 Biscuit 应用与 DeskCard 桌面卡片模式。

---

## English

### 1. What You Need

- Xteink X4 device.
- USB-C data cable.
- Windows, macOS, or Linux computer.
- Python 3 and PlatformIO.
- This repository cloned with submodules.

Clone and prepare the repository:

```bash
git clone --recurse-submodules https://github.com/treetree17/inkboard.git
cd inkboard
```

If you already cloned without submodules:

```bash
git submodule update --init --recursive
```

Install PlatformIO if needed:

```bash
python -m pip install --user platformio
```

On Windows, `py -m platformio` is often the most reliable command form.

### 2. Build Firmware

Default build:

```bash
pio run -e default
```

Windows PowerShell build:

```powershell
$env:PYTHONUTF8='1'
$env:PYTHONIOENCODING='utf-8'
py -m platformio run -e default -j 1
```

The firmware image is generated at:

```text
.pio/build/default/firmware.bin
```

### 3. Flash Over USB

Connect the X4 to your computer with a USB-C data cable, then run:

```bash
pio run -e default -t upload
```

Windows PowerShell:

```powershell
$env:PYTHONUTF8='1'
$env:PYTHONIOENCODING='utf-8'
py -m platformio run -e default -t upload -j 1
```

If the uploader cannot find the device:

- Check that the cable supports data, not only charging.
- Close any serial monitor using the same port.
- Press Reset on the X4 and run the upload command again.
- Check the detected serial port in Device Manager, `pio device list`, or your OS serial device list.

### 4. First Start

After flashing, reset or power-cycle the X4. The firmware opens to the home screen.

Basic buttons:

| Location | Buttons |
| --- | --- |
| Bottom edge | Back, Confirm, Left, Right |
| Right side | Power, Volume Up, Volume Down, Reset |

Common actions:

- Left/Right or Volume Up/Down: move selection or turn pages.
- Confirm: open the selected item.
- Back: return to the previous screen.
- Power: sleep or wake, depending on settings.
- Reset: reboot the device.

### 5. Connect to WiFi

Open:

```text
Settings > System > WiFi Networks
```

Select your network, enter the password, and save it. Saved WiFi credentials are used by file transfer, OPDS/Calibre, OTA update, and DeskCard refresh.

### 6. Transfer Books

Inkboard supports EPUB, XTC, TXT, Markdown, and image-related reader workflows inherited from CrossPoint/crosspet.

To upload files from a browser:

1. Open `File Transfer` from the home screen.
2. Select or connect to a WiFi network.
3. The X4 starts a local web server and shows an address on screen.
4. Open that address from a computer or phone on the same WiFi.
5. Upload books through the web page.

For Calibre wireless transfer:

1. Put the X4 and computer on the same WiFi.
2. Open the file transfer or Calibre connection workflow on the X4.
3. Use the CrossPoint Reader Calibre plugin or Calibre wireless transfer workflow.

### 7. Reading

From the home screen, open a recent book or browse files.

Reader controls:

- Left or Volume Up: previous page.
- Right or Volume Down: next page.
- Confirm: open reader menu.
- Back: leave the reader or go back.

Reader settings include font family, font size, line spacing, margins, paragraph alignment, embedded EPUB styling, hyphenation, orientation, status bar, and refresh frequency.

### 8. Tools and Apps

Open:

```text
Tools
```

Preserved CrossPoint/crosspet tools include Clock, Weather, Pomodoro, Virtual Pet, Sleep Image Picker, Chess, Caro, Sudoku, Minesweeper, and 2048.

Imported Biscuit games:

- Casino, Snake, Tetris, Maze, Dice Roller, Game of Life, Voronoi, Matrix Rain.

Imported Biscuit tools:

- Calculator, QR Generator, Barcode Generator, Morse Code, Unit Converter, Cipher Tools, TOTP, Habit Tracker, Countdown, Etch-A-Sketch, Medical Card, SD File Browser, WiFi QR Share, Event Logger.

Passive network tools:

- WiFi Scanner, BLE Scanner, Tracker Detector, Security Sweep, Host Scanner, Vendor Lookup, BLE Proximity, WiFi Heat Map, Signal Locator.

These network tools use standard passive WiFi/BLE scan or local-network APIs.

### 9. DeskCard Mode

Open:

```text
Tools > DeskCard
```

DeskCard turns the X4 into a low-power desktop information card.

Behavior:

- Confirm: manually fetch and render the current card frame.
- Right: sleep after rendering or enter sleep-card behavior.
- BLE wake trigger: listens for a standard BLE advertisement containing `x4-deskcard`.
- After a wake-triggered refresh, WiFi turns off and the ESP32-C3 enters deep sleep while the e-paper image remains visible.

Server endpoint expected by the firmware:

```text
GET http://deskcard.local/x4/frame.bmp
```

Frame requirements:

- BMP image.
- 800x480 pixels.
- 1-bit color depth.
- Uncompressed BI_RGB.

### 10. Update or Rebuild Later

Pull new changes and update submodules:

```bash
git pull
git submodule update --init --recursive
```

Then rebuild and flash again using the commands above.

### 11. Troubleshooting

- Build cannot find SDK libraries: run `git submodule update --init --recursive`.
- Upload fails: check USB cable, serial port, and close serial monitors.
- WiFi features fail: confirm WiFi credentials in settings and make sure the server/computer is on the same network.
- DeskCard shows an error: check that `deskcard.local` resolves on your network and returns a valid 800x480 1-bit BMP.
- Screen ghosting: increase full refresh frequency in display settings.
- Device freezes: press Reset, then power on again.

---

## 中文

### 1. 准备工作

你需要：

- Xteink X4 设备。
- 支持数据传输的 USB-C 线。
- Windows、macOS 或 Linux 电脑。
- Python 3 和 PlatformIO。
- 带子模块的本仓库。

克隆并准备仓库：

```bash
git clone --recurse-submodules https://github.com/treetree17/inkboard.git
cd inkboard
```

如果已经克隆但没有拉取子模块：

```bash
git submodule update --init --recursive
```

安装 PlatformIO：

```bash
python -m pip install --user platformio
```

Windows 上通常建议使用 `py -m platformio`。

### 2. 编译固件

默认编译：

```bash
pio run -e default
```

Windows PowerShell 推荐命令：

```powershell
$env:PYTHONUTF8='1'
$env:PYTHONIOENCODING='utf-8'
py -m platformio run -e default -j 1
```

编译产物位置：

```text
.pio/build/default/firmware.bin
```

### 3. 通过 USB 刷机

用 USB-C 数据线把 X4 连接到电脑，然后运行：

```bash
pio run -e default -t upload
```

Windows PowerShell：

```powershell
$env:PYTHONUTF8='1'
$env:PYTHONIOENCODING='utf-8'
py -m platformio run -e default -t upload -j 1
```

如果无法找到设备：

- 确认 USB-C 线支持数据传输，不只是充电线。
- 关闭占用串口的串口监视器或其他程序。
- 按一下 X4 的 Reset，再重新运行刷机命令。
- 用设备管理器、`pio device list` 或系统串口列表确认串口是否出现。

### 4. 首次启动

刷机完成后，重启或重新上电 X4。系统会进入主屏幕。

按键：

| 位置 | 按键 |
| --- | --- |
| 底边 | Back、Confirm、Left、Right |
| 右侧 | Power、Volume Up、Volume Down、Reset |

常用操作：

- Left/Right 或 Volume Up/Down：移动选择或翻页。
- Confirm：打开选中项目。
- Back：返回上一层。
- Power：休眠或唤醒，具体行为取决于设置。
- Reset：重启设备。

### 5. 连接 WiFi

进入：

```text
Settings > System > WiFi Networks
```

选择网络，输入密码并保存。保存后的 WiFi 会用于文件传输、OPDS/Calibre、OTA 更新和 DeskCard 刷新。

### 6. 传输书籍

Inkboard 支持 CrossPoint/crosspet 继承来的 EPUB、XTC、TXT、Markdown 以及相关图片阅读流程。

通过浏览器上传：

1. 在主屏幕打开 `File Transfer`。
2. 选择或连接 WiFi。
3. X4 会启动本地网页服务器，并在屏幕上显示访问地址。
4. 用同一 WiFi 下的电脑或手机浏览器打开该地址。
5. 在网页中上传书籍。

通过 Calibre 无线传输：

1. 让 X4 和电脑连接到同一个 WiFi。
2. 在 X4 上打开文件传输或 Calibre 连接流程。
3. 使用 CrossPoint Reader Calibre 插件或 Calibre 的无线传输流程发送书籍。

### 7. 阅读

在主屏幕打开最近阅读，或通过文件浏览器选择书籍。

阅读器按键：

- Left 或 Volume Up：上一页。
- Right 或 Volume Down：下一页。
- Confirm：打开阅读菜单。
- Back：退出阅读或返回。

可调设置包括字体、字号、行距、边距、段落对齐、EPUB 内嵌样式、断字、屏幕方向、状态栏和刷新频率。

### 8. 工具和应用

进入：

```text
Tools
```

保留的 CrossPoint/crosspet 工具包括 Clock、Weather、Pomodoro、Virtual Pet、Sleep Image Picker、Chess、Caro、Sudoku、Minesweeper 和 2048。

导入的 Biscuit 游戏：

- Casino、Snake、Tetris、Maze、Dice Roller、Game of Life、Voronoi、Matrix Rain。

导入的 Biscuit 工具：

- Calculator、QR Generator、Barcode Generator、Morse Code、Unit Converter、Cipher Tools、TOTP、Habit Tracker、Countdown、Etch-A-Sketch、Medical Card、SD File Browser、WiFi QR Share、Event Logger。

被动网络工具：

- WiFi Scanner、BLE Scanner、Tracker Detector、Security Sweep、Host Scanner、Vendor Lookup、BLE Proximity、WiFi Heat Map、Signal Locator。

这些网络工具只使用标准的被动 WiFi/BLE 扫描或本地网络 API。

### 9. DeskCard 模式

进入：

```text
Tools > DeskCard
```

DeskCard 会把 X4 变成低功耗桌面信息卡。

行为：

- Confirm：手动获取并显示当前卡片画面。
- Right：进入睡眠卡片行为。
- BLE 唤醒触发：监听包含 `x4-deskcard` 的标准 BLE 广播。
- BLE 触发刷新完成后，WiFi 会关闭，ESP32-C3 进入深度睡眠，电子纸画面保持显示。

固件期望的服务端接口：

```text
GET http://deskcard.local/x4/frame.bmp
```

图片要求：

- BMP 图片。
- 800x480 像素。
- 1-bit 色深。
- 未压缩 BI_RGB。

### 10. 后续更新或重新编译

拉取新代码并更新子模块：

```bash
git pull
git submodule update --init --recursive
```

然后按前面的命令重新编译并刷机。

### 11. 常见问题

- 编译时找不到 SDK 库：运行 `git submodule update --init --recursive`。
- 刷机失败：检查 USB 数据线、串口和串口监视器占用。
- WiFi 功能失败：检查 WiFi 密码，并确认电脑或服务器与 X4 在同一网络。
- DeskCard 报错：确认网络中能解析 `deskcard.local`，并返回合法的 800x480、1-bit BMP。
- 屏幕残影明显：在显示设置中提高全刷频率。
- 设备卡住：按 Reset，然后重新开机。
