# Known limitations

- **Host test scope:** 21 scenarios compile production algorithm modules. Four HID scenarios use an independent simulator; they do not validate the production TinyUSB sender or the USB descriptor bytes.
- **Endpoint handling:** `hid_controller.c` does not check send function return values. Reset attempts to send two neutral reports consecutively after one readiness check; delivery of both is not guaranteed. Rapid mode changes and disconnects during an active press need direct driver tests and bench validation.
- **Queue overflow:** The 32-entry event queue drops its oldest event when full. The 16-entry HID action queue rejects new actions when full; the main dispatcher currently ignores that return value. Long disconnections or rapid inputs can lose actions. Pending actions can play after enumeration.
- **Timing:** Polling targets a nominal 1 ms cadence. Delays in the superloop can skip encoder transitions; no timing measurements establish a hard sampling or response-time bound. The defined `INPUT_SAMPLE_PERIOD_MS` is descriptive in the current loop, which checks for a changed millisecond counter directly.
- **Microphone trigger:** `0x029F` is a legacy window/desktop usage. The Windows helper changes the default communications recording endpoint. It does not synchronize an application's own mute indicator, cover another selected input, or prevent the OS from processing the original consumer usage.
- **Platform mapping:** Ctrl+C/Ctrl+V are sent literally. macOS applications commonly require GUI/Command modifiers instead. OS/media-player behavior depends on focus and key handling.
- **Board support:** GP25 LED control is for the original Pico/Pico H. Pico W is not supported by that LED implementation.
- **Historical binaries/reports:** Supplied artifacts are preserved, not presented as newly built or newly validated. Older reports may disagree with current mappings or build paths.

These observations document the supplied runtime implementation; repository packaging does not change firmware behavior.
