# Supplied v2 firmware

`desktop_media_controller-v2.uf2` is an unchanged copy of the original project's `build/FLASH_THIS_v2.uf2`. It is provided for the documented Pico/Pico H wiring, with direction inverted and four transitions per detent.

This is a historical, binary-patched image. It was not freshly compiled during repository preparation. The patch's original input and guarded tool are retained in [`archive/`](../../archive/README.md). `board_config.h` expresses the intended configuration for a normal build of the current source; bit-for-bit reproduction is not claimed.

SHA-256 checksums are in [`SHA256SUMS`](SHA256SUMS). Verify before flashing. A checksum checks integrity, not correctness or hardware compatibility. For modified wiring or source, rebuild and use `build/desktop_media_controller.uf2` instead.
