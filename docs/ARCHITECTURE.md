# Firmware architecture

The RP2040 runs a single-core C superloop. Initialization starts TinyUSB, configures GPIO inputs with pull-ups, reads initial states, initializes per-input filters and queues, and starts in Media mode.

## Modules

| Layer | Files | Responsibility |
| --- | --- | --- |
| Hardware | `src/hardware/gpio_input.*`, `status_led.*` | Configure and sample active-low GPIO; drive GP25 mode LED |
| Input | `src/input/debounce.*` | Qualify button levels using a 10 ms elapsed-time threshold; latch press/release events |
| Input | `src/input/encoder.*` | Decode 16 possible previous/current phase pairs; accumulate four transitions per detent |
| Application | `src/application/mode_manager.*` | Distinguish short press from a single long-hold toggle |
| Application | `src/application/event_queue.*` | Store up to 32 events; overwrite oldest on overflow and count drops |
| Mapping | `src/application/control_mapping.*` | Translate an input and current mode into a consumer or keyboard action |
| USB | `src/usb/usb_descriptors.*` | Describe one HID interface with keyboard and consumer report IDs |
| USB | `src/usb/hid_controller.*` | Queue up to 16 actions; send active and neutral reports when mounted/ready |

## Main loop

Each iteration calls `tud_task()`. When the millisecond counter advances, the loop computes elapsed time, samples inputs, updates filters and mode state, enqueues events, and maps queued events to HID actions. It then services the HID sender. There are no application RTOS tasks or application GPIO interrupts; USB service remains in the main context. Application firmware uses static storage.

The sampling interval is nominally 1 ms. Delayed iterations accumulate elapsed time but do not replay missing encoder phase samples. Input timestamps in queued events are currently set to zero. The current mode is read at dispatch time; it is not captured in each queued event.

## Mode state machine

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> Held: Debounced press
    Held --> Idle: Release before threshold / short action
    Held --> Latched: Hold reaches 1000 ms / toggle mode
    Latched --> Idle: Release / no short action
```

On a mode change, the application updates the LED and calls `hid_controller_reset_state()` to flush pending HID actions and attempt neutral reports. That routine is not covered by the existing simulated HID tests; see [limitations](KNOWN_LIMITATIONS.md).

## Test boundaries

Debounce, encoder, mode, mapping, and event-queue modules compile directly into the host suite. GPIO, the main loop, descriptors, and the production HID transport depend on SDK/TinyUSB APIs and are not linked into that suite. The four HID scenarios use a separate model of press/release dispatch, so they establish expected behavior rather than integration coverage.
