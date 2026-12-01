# Troubleshooting

| Symptom | Check |
| --- | --- |
| Pico does not appear as RPI-RP2 | Hold BOOTSEL while connecting; use a data cable and direct USB port |
| Firmware cannot locate SDK | Set `PICO_SDK_PATH` to the SDK root and initialize its `lib/tinyusb` submodule |
| ARM compiler or Ninja missing | Put `arm-none-eabi-gcc`, CMake, Ninja, and Python on PATH before configuring |
| Old CMake cache refers to a different PC | Use a fresh build directory; do not copy a generated build cache between machines |
| Native tests cannot find compiler | Install GCC or Clang; pass `--cc /path/to/compiler` to `scripts/run_tests.py` |
| PowerShell full build stops after tests | Use the current scripts, which run child scripts in separate processes and propagate exit codes |
| Clockwise lowers volume | Toggle `ENCODER_INVERT_DIRECTION` in `board_config.h`, rebuild, and flash |
| One detent needs several clicks or emits too much | Check encoder type and transitions per detent; start with the default four |
| Buttons never trigger | Check common ground, GPIO numbers vs physical pin numbers, and active-low wiring |
| Encoder misses steps at speed | Shorten wiring, inspect contact noise and sample cadence; polling can miss transitions |
| LED never turns on | Hold the encoder for at least one second; GP25 LED code targets Pico/Pico H, not Pico W |
| Copy/paste fails on macOS | Current mappings send Ctrl; change the modifier to GUI/Command for macOS workflows |
| Macro switch 3 does not mute | Build/run the Windows companion and select the target as default communications recording endpoint |
| Meeting app mute indicator differs | Endpoint mute and application mute are separate; confirm the app uses the same input device |
| Switch 3 triggers a desktop/window command | The legacy consumer usage is `0x029F`; the helper does not suppress the OS action |
| Stuck key or lost action near mode/reconnect changes | Inspect the transport/reset limitations; capture USB traffic and record exact reproduction steps |

For a bug report include the firmware commit/hash, board, encoder, host OS, mode, build result, and reproduction steps. See [known limitations](KNOWN_LIMITATIONS.md) and the [bench test checklist](TEST_PLAN.md).
