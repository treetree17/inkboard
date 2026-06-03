# Xteink X4 Inkboard Firmware

Inkboard is an Xteink X4 firmware based on crosspet with selected safe Biscuit apps and a DeskCard desktop card mode.

## Attribution

Inkboard is a fork-derived firmware based on the original CrossPoint/crosspet codebase for the Xteink X4. It keeps the CrossPoint/crosspet reader and system foundation, adds selected Biscuit applications, and uses the Open X4 community SDK submodule. Upstream project licenses and notices are preserved in this repository.

## User Guide

See [USER_GUIDE.md](USER_GUIDE.md) for English and Chinese setup, build, flashing, WiFi connection, file transfer, reading, tools, and DeskCard instructions.

## Features

### Preserved crosspet features

- Reader: EPUB, XTC, TXT/Markdown, bookmarks, custom fonts, custom status bar, orientations, sleep screens.
- Reading tools: OPDS/Calibre browsing, KOReader Sync, reading stats, recent books.
- Apps: Flashcards, Virtual Pet, Clock, Weather, Pomodoro, Sleep Image Picker.
- Games: Chess, Caro, Sudoku, Minesweeper, 2048.
- System: Settings, WiFi file transfer, OTA update, BLE keyboard settings.

### Imported Biscuit games

- Casino: slots, blackjack, roulette, coin flip, higher/lower, loot box.
- Snake, Tetris, Maze, Dice Roller, Game of Life, Voronoi, Matrix Rain.
- Duplicate crosspet games are skipped and remain provided by crosspet.

### Imported Biscuit tools

- Calculator, QR Generator, Barcode Generator, Morse Code, Unit Converter, Cipher Tools.
- TOTP Authenticator and Habit Tracker, using `/crosspet/` storage paths.
- Countdown, Etch-A-Sketch, Medical Card, SD File Browser, WiFi QR Share, Event Logger.
- Clock/Stopwatch remains the crosspet Clock app.

### Passive network tools

- WiFi Scanner, BLE Scanner, Tracker Detector, Security Sweep, Host Scanner.
- Vendor Lookup, BLE Proximity, WiFi Heat Map, Signal Locator.
- These use standard WiFi/BLE scan APIs only. Unsafe Biscuit radio/security modules are not included.

## Build

Install PlatformIO, then run:

```bash
pio run -e default
```

On Windows shells with non-UTF-8 console defaults, use:

```powershell
$env:PYTHONUTF8='1'
$env:PYTHONIOENCODING='utf-8'
py -m platformio run -e default
```

## Flash

With an Xteink X4 connected over USB-C:

```bash
pio run -e default -t upload
```

The built firmware is written to `.pio/build/default/firmware.bin`.

## DeskCard

DeskCard turns the X4 into a low-power dynamic desk card.

- Activity path: Tools > DeskCard.
- Idle behavior: standard BLE scan listens for a wake advertisement containing `x4-deskcard`.
- Manual refresh: press Confirm in DeskCard to fetch and render without sleeping.
- Sleep Card: press Right, or allow a BLE wake-triggered refresh to complete, then the display remains visible while the ESP32-C3 enters deep sleep.

### Server API

- Method: `GET`
- Endpoint: `http://deskcard.local/x4/frame.bmp`
- Response type: `image/bmp`
- Frame format: 800x480, 1-bit BMP, uncompressed BI_RGB.
- Success behavior: the firmware renders the BMP to the e-paper display, turns WiFi off, then enters deep sleep for wake-triggered refreshes.
- Error behavior: invalid HTTP status, missing WiFi credentials, invalid BMP header, wrong size, wrong bit depth, compression, or truncated pixels are shown as an on-device status message; WiFi is turned off before returning to the activity.

## Storage

Imported Biscuit data uses `/crosspet/` paths, including:

- `/crosspet/totp.dat`
- `/crosspet/habits.dat`
- `/crosspet/casino.dat`
- `/crosspet/logs/`
- `/crosspet/drawings/`

## Safety Scope

The firmware intentionally excludes unsafe Biscuit radio/security modules. The included network tools are passive scan or local-network utilities only.
