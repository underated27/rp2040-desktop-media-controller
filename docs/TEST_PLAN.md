# Verification and bench test plan

## Recorded repository preparation result

On **2 December 2026**, all **25/25** existing native scenarios passed on Apple Silicon using Apple Clang with `-std=c11 -Wall -Wextra -Werror`. Reproduce with `python3 scripts/run_tests.py`; no SDK or physical board is required. See the live [Checks workflow](https://github.com/underated27/rp2040-desktop-media-controller/actions/workflows/ci.yml) for CI results.

| Group | Count | What runs |
| --- | --- | --- |
| Debounce | 5 | Production module: clean/bouncy/held/repeated inputs and elapsed-time variations |
| Encoder | 7 | Production module: transition table, both directions, partial/jittered/multiple detents, inversion |
| Mode | 4 | Production module: short, threshold, latched hold, bidirectional switching |
| Mapping | 2 | Production module: media and macro actions |
| Event queue | 3 | Production module: FIFO, saturation policy, interleaved bursts |
| HID logic model | 4 | Simulated dispatcher: consumer/keyboard sequencing, unmounted retention, cycling |

The four HID scenarios do not link `src/usb/hid_controller.c`; descriptor encoding, real transport readiness/failure, reset behavior, GPIO, and the integrated main loop remain outside the host suite. A passing suite is not a claim of complete coverage or certification.

## Build checks

- Native tests on Ubuntu and macOS through GitHub Actions.
- ARM firmware cross-build against SDK 2.1.1, with UF2/ELF/BIN artifacts retained by CI.
- Windows C companion compilation using MSVC, with the executable retained by CI.

The ARM toolchain and Windows environment were not available locally during preparation. GitHub Actions verified the ARM firmware cross-build with SDK 2.1.1 and the Windows companion with MSVC; the native suite also passed on Ubuntu and macOS. The Windows build required explicit linker arguments and local Core Audio GUID definitions checked against Microsoft SDK headers. See the [Checks run](https://github.com/underated27/rp2040-desktop-media-controller/actions/runs/46726027086) and its job logs/artifacts. Supplied old binaries remain separately labeled and are not used as evidence of these source builds.

## Physical acceptance checklist

Record date, firmware commit/hash, board revision, encoder type, wiring, host OS, USB port/cable, and observed result for every check. These checks have not been newly executed during repository preparation.

| ID | Procedure | Expected result |
| --- | --- | --- |
| HW-01 | Connect a flashed Pico normally | Enumerates as Dual-Mode Media & Macro Controller; starts in Media with LED off |
| HW-02 | Turn one detent in each direction | Exactly one intended volume step, correct direction |
| HW-03 | Press switches 1, 2, 3 | Previous, next, play/pause respectively |
| HW-04 | Tap encoder, then hold for ≥1 second | Short action on tap; one mode change on hold; no short action on release |
| HW-05 | Hold for five seconds | Single toggle, LED remains stable |
| HW-06 | In Macro mode press 1, 2, encoder | Ctrl+C, Ctrl+V, Enter; use a disposable text document |
| HW-07 | Run Windows helper and press Macro switch 3 | Default communications recording endpoint mute toggles once per press |
| HW-08 | Close helper, then test switch 3 | Record OS handling of legacy `0x029F`; do not assume microphone mute |
| HW-09 | Switch mode while sending actions | No stuck keyboard modifier or repeating consumer action; inspect USB traffic if possible |
| HW-10 | Disconnect/reconnect during active input | Re-enumerates; record queued/replayed/lost inputs and any stuck state |
| HW-11 | Rotate rapidly and press several switches | Record dropped actions, responsiveness, and direction errors |
| HW-12 | Repeat on each claimed operating system | Document actual media-player and shortcut behavior; Ctrl mappings need macOS adaptation |

Attach actual measurements before making latency, lossless-delivery, or reliability claims. See [known limitations](KNOWN_LIMITATIONS.md) for concrete areas needing deeper tests.
