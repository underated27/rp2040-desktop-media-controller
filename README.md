# RP2040 Desktop Media & Macro Controller

**A physical USB controller for volume, playback, and everyday keyboard shortcuts — built in C on Raspberry Pi Pico.**

[![Checks](https://github.com/underated27/rp2040-desktop-media-controller/actions/workflows/ci.yml/badge.svg)](https://github.com/underated27/rp2040-desktop-media-controller/actions/workflows/ci.yml)
![Platform](https://img.shields.io/badge/platform-RP2040-C51A4A)
![Language](https://img.shields.io/badge/language-C11-00599C)
![USB](https://img.shields.io/badge/USB-HID-6F42C1)

One rotary encoder, three switches, and two operating modes. The firmware translates physical inputs into USB HID consumer-control and keyboard reports using the Pico SDK and TinyUSB. A long press switches modes; the onboard LED shows which mode is active.

Developed as an M.Tech Embedded Systems project: **Design and Implementation of a Dual-Mode USB HID Desktop Media and Macro Controller Using RP2040**.

[Build & flash](#build-and-flash) · [Wiring](#hardware-and-wiring) · [Tests](#verification) · [Technical documentation](#documentation)

## What it does

| Input | Media mode — LED off | Macro mode — LED on |
| --- | --- | --- |
| Encoder clockwise | Volume up | No action |
| Encoder counterclockwise | Volume down | No action |
| Encoder short press | Play / pause | Enter |
| Encoder hold ≥ 1 second | Switch to Macro | Switch to Media |
| Switch 1 | Previous track | Ctrl+C |
| Switch 2 | Next track | Ctrl+V |
| Switch 3 | Play / pause | Microphone trigger; Windows companion required |

The device starts in Media mode. A long hold toggles once; releasing it does not trigger the short-press action.

**Microphone behavior:** Switch 3 sends the legacy Consumer Control usage `0x029F` (AC Desktop Show All Windows). The [Windows companion](windows/README.md) listens for this device and toggles the default **communications recording** endpoint through Core Audio. It is not a universal Teams/Zoom mute key. Without the companion, the operating system may interpret the usage as a desktop/window command.

## Engineering features

- C11 firmware with separate hardware, input, application, and USB modules.
- Nominal 1 ms polling with elapsed-time software debouncing (10 ms threshold).
- A 16-entry quadrature transition table with configurable direction and detent count.
- Finite state machine for short presses, long presses, and mode switching.
- Fixed memory: a 32-event application queue and a 16-action HID queue.
- Press/release HID sequencing serviced from the main loop.
- 25 host test scenarios and automated host, firmware, and Windows build jobs.

## Hardware and wiring

Required: Raspberry Pi Pico/Pico H (RP2040), an EC11/KY-040 encoder with push button, three momentary switches, breadboard/jumpers, and a Micro-USB **data** cable.

| Connection | Pico GPIO | Physical header pin |
| --- | --- | --- |
| Encoder A / CLK | GP2 | 4 |
| Encoder B / DT | GP3 | 5 |
| Encoder push / SW | GP4 | 6 |
| Switch 1 | GP6 | 9 |
| Switch 2 | GP7 | 10 |
| Switch 3 | GP8 | 11 |
| Status LED | GP25 | Onboard |
| Common return | GND | 3 or 8, for example |

Switches connect GPIO to ground; internal pull-ups are enabled. Use **3.3 V** for a powered encoder module and share ground. Never feed 5 V into a Pico GPIO. The GP25 LED implementation targets the original Pico/Pico H; Pico W needs a different LED driver.

![Pico H connection diagram](docs/PICO_H_CONNECTION_DIAGRAM.png)

See [hardware setup](docs/HARDWARE_SETUP.md) and the [editable SVG wiring diagram](docs/PICO_H_CONNECTION_DIAGRAM.svg).

## Build and flash

### 1. Get the source

```sh
git clone https://github.com/underated27/rp2040-desktop-media-controller.git
cd rp2040-desktop-media-controller
```

### 2. Run host tests

Needs Python 3 and GCC or Clang; no board, Pico SDK, or ARM compiler is needed.

```sh
python3 scripts/run_tests.py
```

On Windows, with Python and MinGW GCC on `PATH`:

```powershell
python scripts/run_tests.py --cc gcc
# Or:
powershell -ExecutionPolicy Bypass -File scripts\run_tests.ps1
```

### 3. Build firmware

Install Git, Python 3, CMake 3.13+, Ninja, and an ARM bare-metal toolchain (`arm-none-eabi-gcc`). These are external dependencies. The CI configuration uses **Pico SDK 2.1.1** as a fixed baseline; newer versions require a fresh build check.

Clone the SDK outside this repository:

```sh
git clone --branch 2.1.1 --depth 1 https://github.com/raspberrypi/pico-sdk.git ../pico-sdk
git -C ../pico-sdk submodule update --init --depth 1 lib/tinyusb
export PICO_SDK_PATH="$(cd ../pico-sdk && pwd)"
cmake -S . -B build -G Ninja -DPICO_BOARD=pico -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Windows PowerShell, after cloning and initializing the SDK:

```powershell
$env:PICO_SDK_PATH = (Resolve-Path ..\pico-sdk).Path
powershell -ExecutionPolicy Bypass -File scripts\build_all.ps1
```

The output is `build/desktop_media_controller.uf2`, alongside ELF, BIN, HEX, map, and disassembly files. All generated build outputs are ignored by Git.

### 4. Flash the Pico

1. Disconnect USB, hold **BOOTSEL**, and reconnect the Pico.
2. Release BOOTSEL when the `RPI-RP2` drive appears.
3. Copy `build/desktop_media_controller.uf2` to that drive.
4. The Pico reboots as a keyboard/consumer-control HID device.

A [supplied v2 UF2](firmware/prebuilt/desktop_media_controller-v2.uf2) is preserved for the original wiring. Read its [provenance and checksums](firmware/prebuilt/README.md) before using it. It is a historical artifact with a binary direction patch; it has not been reproduced from source on this Mac. Building current source is the preferred way to generate firmware for changed wiring.

## Configure or extend

| Change | File |
| --- | --- |
| GPIO assignments, debounce/hold times, encoder direction | [`board_config.h`](board_config.h) |
| Media and macro actions | [`control_mapping.c`](src/application/control_mapping.c) |
| Short/long press behavior | [`mode_manager.c`](src/application/mode_manager.c) |
| HID descriptors and report IDs | [`usb_descriptors.c`](src/usb/usb_descriptors.c) |
| USB action queue and sender | [`hid_controller.c`](src/usb/hid_controller.c) |

`ENCODER_INVERT_DIRECTION=1` and four transitions per detent match the supplied wiring. Ctrl+C/Ctrl+V are literal Ctrl shortcuts; macOS Command shortcuts need a mapping change.

## Architecture

```mermaid
flowchart TD
    H["GPIO inputs"] --> I["Debounce and encoder decoder"]
    I --> M["Mode state machine"]
    I --> E["Application event queue: 32"]
    M --> L["Mode LED"]
    M --> E
    E --> C["Mode-dependent action mapping"]
    C --> Q["HID action queue: 16"]
    Q --> U["TinyUSB press/release sender"]
    U --> P["Host keyboard and media controls"]
```

The superloop services TinyUSB, polls inputs when the millisecond counter advances, maps events, and advances HID transmission. The 1 ms interval is nominal, not a measured hard real-time guarantee. The event queue drops the oldest event on overflow; the HID action queue rejects new actions when full.

## Verification

The 25 existing scenarios passed locally with Apple Clang on Apple Silicon and in GitHub Actions on Ubuntu and macOS on **2 December 2026**. The [test plan](docs/TEST_PLAN.md) records scope and hardware checks.

| Layer | Evidence and limits |
| --- | --- |
| Debounce, encoder, mode, mapping, event queue | 21 host scenarios compile the production C modules |
| HID sequencing | 4 scenarios exercise a simulated dispatcher, not `hid_controller.c` or physical USB |
| Pico firmware | ARM cross-build passed against SDK 2.1.1; UF2, ELF, and BIN generated in CI |
| Windows companion | MSVC C build passed and executable generated in CI; endpoint behavior still requires hardware testing |
| Physical board | Bench checklist included; no new electrical or on-target verification performed during repository preparation |

Host test success does not establish complete firmware coverage. Endpoint send failures, queue saturation in the integrated application, mode-switch release handling, and real reconnect behavior still require direct production-driver and hardware validation. See [known limitations](docs/KNOWN_LIMITATIONS.md).

Fresh builds can be downloaded from the artifacts section of the [Checks run](https://github.com/underated27/rp2040-desktop-media-controller/actions/runs/46726027086). Hardware operation has not been re-tested during repository preparation.

## Repository guide

| Location | Contents |
| --- | --- |
| `src/` | Pico application, input processing, hardware drivers, USB code |
| `tests/` | Native C tests and lightweight test framework |
| `scripts/` | Portable test runner, PowerShell build scripts, UF2 converter |
| `windows/` | Native C microphone companion and supplied executable |
| `firmware/prebuilt/` | Supplied v2 UF2 and checksum/provenance notes |
| `docs/` | Architecture, protocol, wiring, testing, troubleshooting |
| `docs/reports/` | Original academic report and project/study guides |
| `archive/` | Guarded binary patch tool and its original input binary |
| `.github/` | Continuous integration and issue/PR templates |

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Hardware and wiring](docs/HARDWARE_SETUP.md)
- [USB HID protocol](docs/USB_HID.md)
- [Test plan and verification scope](docs/TEST_PLAN.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Known limitations](docs/KNOWN_LIMITATIONS.md)
- [Windows companion](windows/README.md)
- [Original reports and study guides](docs/reports/README.md)
- [Contribution guidance](CONTRIBUTING.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)

The original reports are preserved unchanged and may describe older firmware revisions. Current source and Markdown documentation take precedence for build commands and control behavior. No repository-wide license has been selected; third-party files retain their own notices.

## Credits

The accompanying conference report credits **Harris Mohammed, Kiran S, and Abhijay K K**, with **Dr. Shanmugasundaram M**, School of Electronics Engineering, Vellore Institute of Technology. See the original [conference report](docs/reports/conference-report.pdf) for the full author block.
