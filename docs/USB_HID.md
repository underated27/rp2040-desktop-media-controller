# USB HID protocol

The firmware uses TinyUSB to expose one HID interface with two report IDs. It is a full-speed USB device using VID `0xCAFE`, PID `0x4002`, and interrupt-IN endpoint `0x81` with a 5 ms polling interval. These are development identifiers; this project does not establish an allocated commercial VID/PID.

## Reports

| Report ID | Payload excluding ID byte | Wire format |
| --- | --- | --- |
| 1 | 8-byte keyboard report | ID, modifier, reserved, six keycode slots |
| 2 | 2-byte consumer usage | ID, low usage byte, high usage byte |

Keyboard modifiers: left Ctrl is `0x01`. Keycodes: C `0x06`, V `0x19`, Enter `0x28`. A keyboard release uses zero modifiers and zero keycodes. A consumer release uses usage `0x0000`.

| Action | Consumer usage |
| --- | --- |
| Play/pause | `0x00CD` |
| Next track | `0x00B5` |
| Previous track | `0x00B6` |
| Volume increment | `0x00E9` |
| Volume decrement | `0x00EA` |
| Legacy Windows microphone companion trigger | `0x029F` (AC Desktop Show All Windows) |

`0x029F` is not native microphone mute. The [Windows helper](../windows/README.md) filters Raw Input by the controller's VID/PID and consumer report ID, then calls Core Audio to change the default communications recording endpoint. The original OS interpretation of this usage is not suppressed by this helper.

## Sender behavior

The sender queues up to 16 actions. When mounted and ready, it dequeues an action and attempts the active report. On a later ready cycle it attempts the matching neutral report. Unmounted transmission pauses. Reset clears the pending queue and attempts neutral reports for both report types.

This describes intended normal sequencing, not guaranteed delivery: send return values and the readiness of the second reset report are not checked. The existing host HID tests use a separate simulator. Real endpoint failures and resets need production-driver tests and physical verification.

Definitions live in [`usb_descriptors.c`](../src/usb/usb_descriptors.c), [`hid_controller.c`](../src/usb/hid_controller.c), and [`board_config.h`](../board_config.h).
