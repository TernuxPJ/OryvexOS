<div align="center">

<img src="assets/banner.png" alt="OryvexOS Banner" width="100%" />

<br />

<img src="assets/logo.png" width="112" height="112" alt="OryvexOS Logo" />

# OryvexOS

**A fluid, glassmorphic desktop shell for Windows 11 — portable, native C++20, zero system modifications.**

[![CI/CD Build & Release](https://img.shields.io/github/actions/workflow/status/TernuxPJ/OryvexOS/ci-release.yml?style=for-the-badge&logo=githubactions&label=CI%2FCD&color=38BDF8)](../../actions/workflows/ci-release.yml)
[![Platform](https://img.shields.io/badge/Windows%2011-x64-0284C7?style=for-the-badge&logo=windows11&logoColor=white)](#installation--portable-usage)
[![Language](https://img.shields.io/badge/C%2B%2B20-DirectX%2011%20%2F%20D2D1-6366F1?style=for-the-badge&logo=cplusplus&logoColor=white)](#architecture--tech-stack)
[![License](https://img.shields.io/badge/License-MIT-0EA5E9?style=for-the-badge)](LICENSE)

[**Download Latest Release**](../../releases/latest) · [**Features**](#features) · [**Build from Source**](#build-from-source) · [**Keyboard Shortcuts**](#keyboard-shortcuts) · [**Configuration**](#configuration)

</div>

---

## Overview

**OryvexOS** transforms Windows 11 into a cohesive, physics-driven glassmorphic desktop environment with a floating Dock, Dynamic Notch, Control Center, native Genie & jelly window motion, unified right-click Context Menu, and instant Search — all running cleanly in user space with **no administrator rights** and **zero modifications to Windows system files**.

Quit OryvexOS (or press the emergency exit hotkey) at any time and your original Windows taskbar, snap behavior, cursors, and window states return automatically.

---

## Features

### Floating Glass Dock
- Replaces the Windows taskbar cleanly with pinned & active apps, notification badges, a **Downloads** stack, and a drag-to-delete **Recycle Bin**.
- Smooth spring-driven show/hide, fluid icon magnification, launch bounce, and live window hover previews.
- Right-click Jump Lists, drag-to-reorder icons, app hiding, and multi-monitor edge switching across **bottom, top, left, or right** screen edges (hold `Alt` and drag).

### Dynamic Notch
- Compact top-edge time pill that organically morphs and expands with spring physics for **volume changes**, **incoming notifications**, **now-playing media controls**, **active timers**, and device/battery alerts.
- Built-in **File Shelf**: drag files onto the notch to park them temporarily and drag them out into any app.
- Live microphone/camera privacy indicator dots and auto-hide mode when idle or in fullscreen apps/games.

### Control Center & Volume Mixer
- Single translucent glass panel housing **Wi-Fi network selection**, Bluetooth, Dark/Light theme switch, Keep Awake, Silent Mode, Timer, Microphone toggle, Calendar, Weather, News, and Laptop Battery telemetry.
- Integrated **Per-App Volume Mixer** and **Clipboard History**.

### Physics-Driven Motion & Window Effects
- Unified **OryvexOS Motion Engine** (`src/oryvex_design.h`) with normalized spring curves, snappy Apple-grade ease-out enter (`in`) transitions, crisp accelerated ease-in exit (`out`) dismissals, and mid-flight interruptibility.
- Monitor-synchronized 60–240 Hz frame pacing (`ritmo.h` + `vetro::Battito`) so mixed-refresh multi-monitor setups stay silky smooth.
- **Genie** minimize/restore into the Dock, bouncy open/close transitions, and live-content jelly drag physics.

### Unified Context Menu & Search
- **Right-Click Menu:** Consolidates desktop and File Explorer actions into a single frosted Liquid Glass menu (no more *"Show more options"*), with quick **Run as administrator**.
- **Search (`Win+Tab`) & Window Overview (`Alt+Tab`):** Fast indexed search for apps, files, settings, and quick math with luminous edge glow, plus a clean live-thumbnail window switcher.
- **Window Snapping & Custom Cursors:** Smooth glass snap previews (`Win+Left`/`Right`, `Win+Z` layouts) and drag-and-drop `.zip`/`.rar`/`.7z` cursor packs that automatically restore on exit.

> **Screenshots & Previews:** Add your own captures in `assets/screenshots/` (e.g., `assets/screenshots/dock.png`, `assets/screenshots/notch.png`, `assets/screenshots/control-center.png`) to showcase your desktop setup.

---

## Installation & Portable Usage

1. Download **`OryvexOS-vX.Y.Z-win64-portable.zip`** (or standalone **`OryvexOS.exe`**) from the [**Latest Release**](../../releases/latest).
2. Extract anywhere on your PC and launch **`OryvexOS.exe`**.
3. No installer, no admin privileges, and no system file changes required.

> **SmartScreen Notice:** Because `OryvexOS.exe` is an unsigned open-source binary, Windows SmartScreen may prompt on first run. Click **More info** -> **Run anyway**.

### How to Quit Safely
- Right-click an empty area of the Dock -> **Quit OryvexOS**
- Open **Settings -> General -> Quit OryvexOS**
- Press **`Ctrl + Alt + Shift + F12`** (Emergency Exit handled by the watchdog guardian process — restores Windows immediately even if the main UI is busy)

---

## Build from Source

OryvexOS compiles natively on Windows 11 using **MSYS2 UCRT64** (`mingw-w64-ucrt-x86_64-gcc`).

### Prerequisites
1. Install [MSYS2](https://www.msys2.org/) (default path `C:\msys64`).
2. In the **MSYS2 UCRT64** terminal, install the C++20 toolchain:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-binutils
   ```

### Compile
From Windows Command Prompt (`cmd`) or PowerShell in the repository root:

```cmd
powershell -ExecutionPolicy Bypass -File build.ps1
```

For a **Debug build** with full symbols and diagnostic hooks (`OryvexOS-debug.exe`):

```cmd
powershell -ExecutionPolicy Bypass -File build.ps1 -DebugBuild
```

Run with `--log` to write detailed runtime diagnostics for troubleshooting:

```cmd
OryvexOS.exe --log
```

---

## Keyboard Shortcuts

| Shortcut | Action |
| :--- | :--- |
| `Alt + Tab` | Open live Window Overview |
| `Win + Tab` | Open OryvexOS Search (apps, files, settings, math) |
| `Ctrl + Win + T` | Toggle Always-on-Top for the active window |
| `Win + Left` / `Win + Right` | Snap active window to left/right half |
| `Win + Z` | Open Snap Layout picker for active window |
| `Alt + Drag` (on Dock) | Move Dock to bottom, top, left, or right screen edge |
| `Shift + Right-Click` | Open native Windows context menu |
| `Ctrl + Alt + Shift + F12` | Emergency exit & immediate Windows restoration |

---

## Configuration

OryvexOS stores all user preferences cleanly in user space (no admin access needed):

- **Settings & State (Registry):** `HKCU\Software\OryvexOS` and `HKCU\Software\OryvexOS\Impostazioni`
- **Custom Cursors & Updater Cache:** `%LOCALAPPDATA%\OryvexOS\`
- **Extracted Wallpapers:** `%USERPROFILE%\Pictures\OryvexOS\`
- **Startup Entry (optional):** `HKCU\Software\Microsoft\Windows\CurrentVersion\Run\OryvexOS`

---

## Project Structure

```text
OryvexOS/
├── .github/workflows/ci-release.yml   # Automated Windows UCRT64 CI/CD & Releases
├── src/                               # Native C++20 runtime (oryvexos.cpp + modular headers)
├── resources/                         # Win32 resources (icona.rc, icons, 4K wallpapers in sfondi/)
├── assets/                            # Branding assets (banner.png, logo.png, logo-256.png, oryvexos.ico)
├── build.ps1                          # Primary MSYS2 UCRT64 build script
├── compila.ps1                        # Compatibility wrapper for build.ps1
├── LICENSE                            # MIT License
└── README.md
```

---

## Architecture & Tech Stack

- **Core Runtime (`src/oryvexos.cpp`):** Native Win32 event loop, low-level keyboard/mouse hooks on dedicated threads, WinEvent window lifecycle tracker, and crash-safe guardian watchdog process.
- **Design & Motion Engine (`src/oryvex_design.h`, `src/ritmo.h`, `src/vetro.h`, `src/liquido.h`):** Unified dark/light glassmorphism tokens, 1px specular rim lighting, normalized spring curves, interruptible `Spring1D` physics, and per-monitor DXGI/high-resolution waitable timer vblank pacing.
- **Graphics Stack:** Direct3D 11, DXGI, DirectComposition, Direct2D, DirectWrite, DWM Acrylic/Backdrop APIs, and Windows Graphics Capture (`viva.h`).
- **CI/CD Automation (`.github/workflows/ci-release.yml`):** Automated Windows UCRT64 release & debug builds, pre-flight integrity checks, PE import & warning diagnostics, uploaded debug/log artifacts, SHA-256 checksums, automatic semantic git tagging, and GitHub Release publishing.

---

## Contributing

1. Fork the repository and create a feature branch (`git checkout -b feat/your-improvement`).
2. Keep all features portable (no admin elevation or system file edits) and preserve clean Windows restoration on exit.
3. Open a Pull Request — the GitHub Actions CI pipeline will automatically compile both Release and Debug binaries and attach full build logs.

---

## License & Credits

Licensed under the **MIT License** — see [`LICENSE`](LICENSE) for details.

**Credits:** OryvexOS is built upon and reimagined from the open-source [FluidWin](https://github.com/clooudfn/FluidWin) project originally created by **Clooudy** (MIT License).
