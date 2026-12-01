# Windows microphone companion (C)

The Pico sends Consumer Control usage `0x029F` in Macro mode on Switch 3. That usage means AC Desktop Show All Windows; the companion converts this project's trigger into a Core Audio endpoint-mute toggle. It listens only to consumer reports from `VID_CAFE&PID_4002`.

## Build

From this directory with MinGW-w64 GCC on Windows:

```bat
gcc -std=c11 -O2 -Wall -Wextra mic_mute_bridge.c -o mic_mute_bridge.exe -lole32 -luuid -luser32
```

Or in a Visual Studio Developer Command Prompt:

```bat
cl /TC /W4 /O2 mic_mute_bridge.c /Fe:mic_mute_bridge.exe /link ole32.lib uuid.lib user32.lib
```

The [Checks workflow](https://github.com/underated27/rp2040-desktop-media-controller/actions/workflows/ci.yml) also compiles this source on Windows and uploads the result as an artifact. A successful build does not validate endpoint behavior.

The source stores the three required Core Audio GUIDs as local constants so plain C linking works with both Windows SDK and MinGW-w64 header conventions. The values match Microsoft's [mmdeviceapi.h](https://github.com/microsoft/win32metadata/blob/main/generation/WinSDK/RecompiledIdlHeaders/um/mmdeviceapi.h) and [endpointvolume.h](https://github.com/microsoft/win32metadata/blob/main/generation/WinSDK/RecompiledIdlHeaders/um/endpointvolume.h). The MSVC build was verified in [GitHub Actions](https://github.com/underated27/rp2040-desktop-media-controller/actions/runs/46726027086); microphone operation still needs a physical Windows test.

## Run

Run the compiled `mic_mute_bridge.exe` and leave its console open. Hold the encoder button for about a second to enter Macro mode (LED on), then press Switch 3. Each press toggles the **default Windows communications recording endpoint**. Close the console to stop it; it is not installed as a startup service. Run one helper instance only.

The original supplied executable is preserved at [`prebuilt/mic_mute_bridge.exe`](prebuilt/mic_mute_bridge.exe), with a SHA-256 checksum in [`prebuilt/SHA256SUMS`](prebuilt/SHA256SUMS). It was imported unchanged and was not rebuilt or executed during repository preparation. Compile the source or use a successful CI artifact when you need a traceable new build.

## Limits

- A meeting app using another input device will not be muted by this endpoint change.
- App mute icons may differ from Windows endpoint state.
- The helper does not suppress the OS's own handling of `0x029F`.
- The literal Ctrl+C/Ctrl+V macros elsewhere in the firmware are unrelated to this helper.
- Windows audio behavior requires local testing; this program cannot run on macOS/Linux.
