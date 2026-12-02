# Hardware Components — Smart Visitor Token System

## 1. Arduino Uno / Nano

| Spec | Value |
|---|---|
| Microcontroller | ATmega328P |
| Operating Voltage | 5V |
| Digital I/O Pins | 14 (Uno) / 22 (Nano) |
| Analog Input Pins | 6 |
| Flash Memory | 32 KB |
| SRAM | 2 KB |
| Clock Speed | 16 MHz |

**Used for:** Central processing — reads RFID, drives LCD, scans keypad, controls buzzer.

---

## 2. MFRC522 RFID Module

| Spec | Value |
|---|---|
| Operating Frequency | 13.56 MHz |
| Operating Voltage | 3.3V (NOT 5V) |
| Interface | SPI |
| Supported Cards | Mifare Classic 1K, Mifare Ultralight |
| Read Range | ~3–5 cm (standard antenna) |
| Communication Speed | Up to 10 Mbit/s |

**Used for:** Reading unique IDs from RFID cards/fobs tapped by visitors.

> ⚠️ **Always power MFRC522 from the 3.3V pin on Arduino. 5V will damage the module.**

---

## 3. 16×2 LCD Display (HD44780 Compatible)

| Spec | Value |
|---|---|
| Character Grid | 16 columns × 2 rows |
| Interface | 4-bit or 8-bit parallel |
| Operating Voltage | 5V |
| Backlight | LED (Blue/Green) |
| Character Size | 5×8 dots |

**Used for:** Displaying welcome messages, token numbers, admin menu, and system status.

A 10kΩ potentiometer connects to the V0 (contrast) pin to adjust display visibility.

---

## 4. 4×4 Matrix Keypad (Membrane)

| Spec | Value |
|---|---|
| Keys | 16 (0–9, A–D, *, #) |
| Interface | 8-wire (4 rows + 4 columns) |
| Operating Voltage | 3.3V – 5V |
| Type | Membrane / tactile |

**Used for:** Admin PIN entry and admin menu navigation.

---

## 5. Active Buzzer (5V)

| Spec | Value |
|---|---|
| Operating Voltage | 5V |
| Type | Active (built-in oscillator) |
| Sound Level | ~85 dB |

**Used for:** Audio feedback:
- Single short beep → successful registration
- Double beep → check-out
- Long beep → error / wrong PIN

---

## 6. RFID Cards / Tags (Mifare Classic 1K)

| Spec | Value |
|---|---|
| Frequency | 13.56 MHz |
| Memory | 1 KB (16 sectors × 4 blocks) |
| UID Length | 4 bytes |
| Standard | ISO/IEC 14443 Type A |

**Used for:** Each visitor carries one card; the 4-byte UID uniquely identifies them.

---

## Passive Components

| Component | Value | Purpose |
|---|---|---|
| Potentiometer | 10 kΩ | LCD contrast control |
| Resistor | 220 Ω | LCD backlight current limit |
| Breadboard | Full-size | Circuit prototyping |
| Jumper Wires | M-M, various lengths | Connections |
