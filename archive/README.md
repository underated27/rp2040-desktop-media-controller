# Historical direction patch

The original Windows-built firmware used the opposite encoder direction. The supplied v2 artifact was generated using `patch_encoder_direction.py` and `scripts/bin2uf2.py` when the original ARM toolchain was unavailable.

The patch verifies the complete SHA-256 digest of the supplied original binary and the exact six-byte instruction sequence at offset `0x368`. It changes the direction argument while preserving four transitions per detent. This is historical provenance, not the normal build path. The current source sets direction inversion in `board_config.h`.

`desktop_media_controller-original.bin` is included only as the exact guarded patch input. Do not flash it for the documented wiring. Running the archived tool writes `desktop_media_controller_v2.bin` in this directory; that generated output is ignored. Use a current source build for development.
