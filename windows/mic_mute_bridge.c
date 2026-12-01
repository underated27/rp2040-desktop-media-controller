/*
 * Native C companion for the RP2040 Desktop Media Controller on Windows.
 *
 * The existing Pico firmware sends Consumer Control report ID 2 with usage
 * 0x029F when switch 3 is pressed in Macro Mode. USB defines 0x029F as
 * "AC Desktop Show All Windows", NOT microphone mute. For compatibility with
 * the firmware already on the board, this process treats that report from
 * VID_CAFE/PID_4002 as a private trigger and toggles the default Windows
 * communications recording endpoint via Core Audio.
 *
 * This is C (not C++ or C#). Windows SDK or MinGW-w64 headers are required.
 */

#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

/* Windows SDK interface IDs, stored locally so plain C builds do not depend
 * on SDK-specific UUID library exports. Values match Microsoft's SDK headers:
 * mmdeviceapi.h and endpointvolume.h.
 */
static const CLSID PICO_CLSID_DEVICE_ENUMERATOR =
    {0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
static const IID PICO_IID_DEVICE_ENUMERATOR =
    {0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
static const IID PICO_IID_ENDPOINT_VOLUME =
    {0x5cdf2c82, 0x841e, 0x4546, {0x97, 0x22, 0x0c, 0xf7, 0x40, 0x78, 0x22, 0x9a}};

#define REPORT_ID_CONSUMER 2u
#define MIC_TRIGGER_USAGE 0x029Fu
#define WINDOW_CLASS_NAME L"PicoMediaControllerRawInput"
#define SINGLE_INSTANCE_NAME L"Local\\PicoDesktopMediaMicMuteBridge"

static HANDLE g_last_device = NULL;
static BOOL g_trigger_down = FALSE;

static BOOL is_our_pico(HANDLE device)
{
    UINT chars = 0;
    WCHAR *name;
    BOOL matches = FALSE;

    if (GetRawInputDeviceInfoW(device, RIDI_DEVICENAME, NULL, &chars) != 0 ||
        chars == 0 || chars > 32768) {
        return FALSE;
    }

    name = (WCHAR *)calloc((size_t)chars + 1, sizeof(WCHAR));
    if (name == NULL) return FALSE;

    if (GetRawInputDeviceInfoW(device, RIDI_DEVICENAME, name, &chars) != (UINT)-1) {
        name[chars] = L'\0';
        CharUpperBuffW(name, (DWORD)wcslen(name));
        matches = (wcsstr(name, L"VID_CAFE&PID_4002") != NULL);
    }
    free(name);
    return matches;
}

static void toggle_default_microphone(void)
{
    IMMDeviceEnumerator *enumerator = NULL;
    IMMDevice *device = NULL;
    IAudioEndpointVolume *volume = NULL;
    BOOL muted = FALSE;
    HRESULT hr;

    hr = CoCreateInstance(&PICO_CLSID_DEVICE_ENUMERATOR, NULL, CLSCTX_INPROC_SERVER,
                          &PICO_IID_DEVICE_ENUMERATOR, (void **)&enumerator);
    if (SUCCEEDED(hr)) {
        hr = IMMDeviceEnumerator_GetDefaultAudioEndpoint(
            enumerator, eCapture, eCommunications, &device);
    }
    if (SUCCEEDED(hr)) {
        hr = IMMDevice_Activate(device, &PICO_IID_ENDPOINT_VOLUME,
                                CLSCTX_ALL, NULL, (void **)&volume);
    }
    if (SUCCEEDED(hr)) hr = IAudioEndpointVolume_GetMute(volume, &muted);
    if (SUCCEEDED(hr)) hr = IAudioEndpointVolume_SetMute(volume, !muted, NULL);

    if (SUCCEEDED(hr)) {
        printf("Default microphone: %s\n", muted ? "UNMUTED" : "MUTED");
        fflush(stdout);
    } else {
        fprintf(stderr, "Microphone toggle failed (Windows error 0x%08lX).\n",
                (unsigned long)hr);
        fflush(stderr);
    }

    if (volume != NULL) IAudioEndpointVolume_Release(volume);
    if (device != NULL) IMMDevice_Release(device);
    if (enumerator != NULL) IMMDeviceEnumerator_Release(enumerator);
}

static void process_raw_input(HRAWINPUT input_handle)
{
    UINT bytes = 0;
    RAWINPUT *raw;
    UINT received;
    size_t data_offset;
    DWORD report_size;
    DWORD report_count;
    DWORD i;

    /* RAWINPUT's C sizeof includes its larger mouse union arm. A valid
       three-byte HID report can be smaller, so check the actual HID minimum. */
    if (GetRawInputData(input_handle, RID_INPUT, NULL, &bytes,
                        sizeof(RAWINPUTHEADER)) != 0 ||
        bytes < sizeof(RAWINPUTHEADER) + 2 * sizeof(DWORD) + 3) {
        return;
    }
    raw = (RAWINPUT *)malloc(bytes);
    if (raw == NULL) return;

    received = GetRawInputData(input_handle, RID_INPUT, raw, &bytes,
                               sizeof(RAWINPUTHEADER));
    if (received == (UINT)-1 || received != bytes || raw->header.dwType != RIM_TYPEHID ||
        !is_our_pico(raw->header.hDevice)) {
        free(raw);
        return;
    }

    if (raw->header.hDevice != g_last_device) {
        g_last_device = raw->header.hDevice;
        g_trigger_down = FALSE;
    }

    data_offset = (size_t)((BYTE *)raw->data.hid.bRawData - (BYTE *)raw);
    report_size = raw->data.hid.dwSizeHid;
    report_count = raw->data.hid.dwCount;
    if (bytes < data_offset || report_size < 3 || report_size > 64 ||
        report_count == 0 || report_count > (bytes - data_offset) / report_size) {
        free(raw);
        return;
    }

    for (i = 0; i < report_count; ++i) {
        const BYTE *report = raw->data.hid.bRawData + (size_t)i * report_size;
        UINT usage;
        if (report[0] != REPORT_ID_CONSUMER) continue;
        usage = (UINT)report[1] | ((UINT)report[2] << 8);
        if (usage == MIC_TRIGGER_USAGE) {
            if (!g_trigger_down) {
                g_trigger_down = TRUE;
                toggle_default_microphone();
            }
        } else if (usage == 0) {
            g_trigger_down = FALSE;
        }
    }
    free(raw);
}

static LRESULT CALLBACK listener_window_proc(HWND window, UINT message,
                                              WPARAM wparam, LPARAM lparam)
{
    if (message == WM_INPUT) {
        process_raw_input((HRAWINPUT)lparam);
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

int main(void)
{
    HANDLE instance_lock;
    HRESULT hr;
    WNDCLASSW window_class = {0};
    HWND window;
    RAWINPUTDEVICE input_device = {0};
    MSG message;
    BOOL message_result;
    int result = 1;

    instance_lock = CreateMutexW(NULL, TRUE, SINGLE_INSTANCE_NAME);
    if (instance_lock == NULL) {
        fprintf(stderr, "Could not create the companion lock.\n");
        return 1;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        puts("Mic mute companion is already running.");
        CloseHandle(instance_lock);
        return 0;
    }

    hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) {
        fprintf(stderr, "Could not initialize Windows audio (0x%08lX).\n",
                (unsigned long)hr);
        goto done;
    }

    window_class.lpfnWndProc = listener_window_proc;
    window_class.hInstance = GetModuleHandleW(NULL);
    window_class.lpszClassName = WINDOW_CLASS_NAME;
    if (RegisterClassW(&window_class) == 0) {
        fprintf(stderr, "Could not register the HID listener window.\n");
        goto done_com;
    }
    window = CreateWindowExW(0, WINDOW_CLASS_NAME, L"Pico Mic Mute",
                             0, 0, 0, 0, 0, NULL, NULL,
                             window_class.hInstance, NULL);
    if (window == NULL) {
        fprintf(stderr, "Could not create the HID listener window.\n");
        goto done_class;
    }

    input_device.usUsagePage = 0x0C; /* Consumer Control */
    input_device.usUsage = 0x01;
    input_device.dwFlags = RIDEV_INPUTSINK; /* Receive when another app is active */
    input_device.hwndTarget = window;
    if (!RegisterRawInputDevices(&input_device, 1, sizeof(input_device))) {
        fprintf(stderr, "Could not register the Pico HID listener (error %lu).\n",
                (unsigned long)GetLastError());
        goto done_window;
    }

    puts("Ready. Hold the encoder button for one second to enter Macro Mode,");
    puts("then press Switch 3 to toggle the default Windows microphone.");
    puts("Leave this window open. Close it to stop mic mute.");
    fflush(stdout);

    while ((message_result = GetMessageW(&message, NULL, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    result = (message_result == 0) ? 0 : 1;

    input_device.dwFlags = RIDEV_REMOVE;
    input_device.hwndTarget = NULL;
    RegisterRawInputDevices(&input_device, 1, sizeof(input_device));
done_window:
    DestroyWindow(window);
done_class:
    UnregisterClassW(WINDOW_CLASS_NAME, window_class.hInstance);
done_com:
    CoUninitialize();
done:
    ReleaseMutex(instance_lock);
    CloseHandle(instance_lock);
    return result;
}
