# Crosspet + Biscuit 固件合并任务

## 目标

基于 crosspet，从 Biscuit 搬入所有工具和游戏（排除 RF/安全攻击功能），添加 DeskCard 桌面便签功能，构建一个完整的 Xteink X4 开源固件项目。

## 仓库

- **基础**: https://github.com/trilwu/crosspet
- **供体**: https://github.com/yattsu/biscuit
- **参考**: https://github.com/op7418/ai-desk-card（DeskCard 架构参考，仅读取不搬代码）

## 保留 crosspet 已有功能

crosspet 的 Reader、Games、Tools、Pet、Settings、Reading Stats 全部保留不动。与 Biscuit 重复的功能跳过。

## 从 Biscuit 搬入

### 全部游戏

Casino（slots、blackjack、roulette、coin flip、higher/lower、loot box）、Minesweeper、Sudoku、Chess、Snake、Tetris、Maze、Dice Roller、Game of Life、Voronoi、Matrix Rain。与 crosspet 已有游戏重复的跳过。

### 全部工具

Calculator、QR Generator、Barcode Generator、Morse Code、Unit Converter、Cipher Tools、TOTP Authenticator、Habit Tracker、Countdown、Etch-A-Sketch、Medical Card、File Browser、WiFi QR Share、Event Logger、Clock/Stopwatch。

### 安全的网络工具

仅保留使用标准 WiFi/BLE 扫描（非混杂模式）的工具：WiFi Scanner、BLE Scanner、Tracker Detector、Security Sweep、Host Scanner、Vendor Lookup、BLE Proximity、WiFi Heat Map、Signal Locator。

## 不搬入

- 所有使用 WiFi 混杂模式（promiscuous mode）的功能——存在数据竞争
- 所有主动发射信号的攻击功能
- Radio 状态泄漏的 Defense 功能
- 死代码（Duress 模式）
- Comms 全部

## DeskCard

新建 DeskCardActivity，将 X4 变为桌面动态便签。参考 ai-desk-card 的 Architecture C：BLE 低功耗监听 → 收到唤醒信号 → WiFi HTTP 拉取 800×480 1-bit BMP 帧 → 渲染到墨水屏 → 关 WiFi → 深度睡眠。支持手动触发和 Sleep Card（名片信息断电永久显示）。

## 环境

- 硬件：Xteink X4，ESP32-C3（RISC-V, 160MHz, 380KB SRAM, 16MB Flash）
- 屏幕：800×480，1-bit 单色墨水屏
- 构建：PlatformIO + Arduino
- 编译命令：pio run -e default
- 两个仓库的 Activity 架构完全相同

## 交付要求

1. 可编译的 PlatformIO 项目，pio run -e default 编译通过，无 error
2. crosspet 已有功能全部保留，无回归
3. Biscuit 的工具和游戏按上述规则搬入，已注册到对应菜单
4. DeskCardActivity 实现完成，BLE 唤醒 + HTTP 拉帧架构可用
5. TOTP 和 HabitTracker 的数据文件路径已从 /biscuit/ 改为 /crosspet/
6. 无任何 RF/安全攻击相关代码残留
7. README.md 记录功能清单、编译方法、刷机方法、DeskCard 服务器端 API 说明
8. git 提交历史清晰，每个功能模块独立提交
