# Hardware Setup and Wiring Guide

## Project Title
**Design and Implementation of a Dual-Mode USB HID Desktop Media and Macro Controller Using RP2040**

---

## 1. Bill of Materials (BOM)

| Item | Component Description | Quantity | Purpose |
|:---:|:---|:---:|:---|
| 1 | Raspberry Pi Pico (RP2040 Microcontroller Board) | 1 | Main Embedded Controller |
| 2 | Incremental Rotary Encoder with Momentary Push Button (e.g. EC11) | 1 | Volume Control / Mode Toggle |
| 3 | Mechanical Keyboard Switches (Cherry MX, Gateron, Outemu or similar) | 3 | Dedicated Action / Macro Keys |
| 4 | Micro-USB to USB-A Cable (Data & Power capable) | 1 | USB HID Connection & Power Supply |
| 5 | Solderless Breadboard or Custom PCB | 1 | Circuit Prototyping Base |
| 6 | Jumper Wires (Solid Core 22 AWG or Dupont) | ~12 | Signal and Ground Connections |
| 7 | *(Optional)* 0.1 uF (100 nF) Ceramic Capacitors | 2 | Hardware RC Filter for Encoder A/B lines |
| 8 | *(Optional)* 4.7k - 10k Ohm Resistors | 3-5 | External Pull-ups in high-EMI environments |

---

## 2. GPIO Wiring Table

All switches and encoder inputs are wired with an **active-low convention**, connected between the designated RP2040 GPIO pin and common Ground (GND).

| RP2040 Pin | Physical Pin # | Connected Peripheral | Signal Name | Electrical Logic | Configuration |
|:---:|:---:|:---|:---|:---|:---|
| **GPIO 2** | Pin 4 | Rotary Encoder Phase A | `ENC_A` | Active-Low Quadrature | Internal Pull-Up Enabled |
| **GPIO 3** | Pin 5 | Rotary Encoder Phase B | `ENC_B` | Active-Low Quadrature | Internal Pull-Up Enabled |
| **GPIO 4** | Pin 6 | Rotary Encoder Push Button | `ENC_BTN` | Active-Low Momentary | Internal Pull-Up Enabled |
| **GPIO 6** | Pin 9 | Mechanical Switch 1 | `SW_1` | Active-Low Momentary | Internal Pull-Up Enabled |
| **GPIO 7** | Pin 10 | Mechanical Switch 2 | `SW_2` | Active-Low Momentary | Internal Pull-Up Enabled |
| **GPIO 8** | Pin 11 | Mechanical Switch 3 | `SW_3` | Active-Low Momentary | Internal Pull-Up Enabled |
| **GPIO 25** | Onboard | Status Indicator LED | `LED_MODE` | Active-High Drive | Push-Pull Output (Onboard) |
| **GND** | Pin 3, 8, 13, 18, 23, 28, 38 | Common Ground Rail | `GND` | Ground Reference (0V) | Common Ground Bus |

---

## 3. Schematic and Circuit Topology

### 3.1 Connection diagram

![Pico H wiring](PICO_H_CONNECTION_DIAGRAM.png)

[Editable SVG](PICO_H_CONNECTION_DIAGRAM.svg)

For powered KY-040 modules use 3.3 V and common ground. Confirm module labels before connecting; A/B order varies. Never apply 5 V to a Pico GPIO.

### 3.2 Rotary Encoder (EC11) Pinout Details
Most 5-pin mechanical rotary encoders have two sides:
- **3-pin side (Quadrature Output)**:
  - Pin A -> Raspberry Pi Pico **GPIO 2**
  - Pin C (Common / Center pin) -> **GND**
  - Pin B -> Raspberry Pi Pico **GPIO 3**
- **2-pin side (Push Button Switch)**:
  - Switch Pin 1 -> Raspberry Pi Pico **GPIO 4**
  - Switch Pin 2 -> **GND**

### 3.3 Mechanical Switches Pinout Details
Each standard 2-pin mechanical keyboard switch (MX footprint):
- Pin 1 -> Respective GPIO pin (GPIO 6, GPIO 7, or GPIO 8)
- Pin 2 -> **GND**

---

## 4. Electrical Design Considerations

### 4.1 Internal Pull-Up Resistors
The RP2040 microcontroller incorporates internal pull-up resistors on each general-purpose I/O pin with a nominal resistance of approximately **50 kΩ to 80 kΩ** (typically 56 kΩ at 3.3V).
- When a switch contact is open (unpressed), the internal resistor holds the GPIO input safely at **3.3V (Logic HIGH / 1)**.
- When a switch contact closes (pressed), the pin is shunted directly to **GND (0V / Logic LOW / 0)**.
- Power consumption while a button is depressed is minimal:
  \[
  I = \frac{V_{DD}}{R_{pullup}} = \frac{3.3\,\text{V}}{56\,\text{k}\Omega} \approx 59\,\mu\text{A}
  \]

### 4.2 When External Pull-Up Resistors Are Recommended
While internal pull-ups are sufficient for benchtop prototypes and short wire runs (< 15 cm):
- For long wire harnesses (> 20 cm) or electrically noisy environments (near electric motors, unshielded switching regulators), the 50 kΩ internal pull-up is relatively high-impedance.
- External **4.7 kΩ to 10 kΩ pull-up resistors** connected between each GPIO pin and the 3.3V supply (Pico Pin 36 `3V3(OUT)`) provide stronger noise immunity, lower rise times, and stiffer bus termination.
- Optional 100 nF ceramic capacitors placed in parallel with encoder pins A and B to ground can provide an analog low-pass RC filter (\(f_c \approx 300\,\text{Hz}\)) to suppress severe high-frequency contact chatter prior to software debouncing.

---

## 5. Verification Checklist

Before connecting USB power:
1. Ensure all switch commons are tied to the same **GND** bus.
2. Verify with a digital multimeter that no GPIO pin is shorted to `VBUS` (5V) or `3V3(OUT)`.
3. Check that mechanical switches actuate cleanly without physical binding.
4. Verify that turning the rotary encoder clockwise increases volume in Media Mode (if direction is inverted, set `ENCODER_INVERT_DIRECTION` to `1` in `board_config.h`).
