# 🏷️ Smart Visitor Token System

> An Arduino-based RFID visitor management system that automatically assigns token numbers to visitors upon card tap, with LCD display feedback and admin controls via a 4×4 keypad.

---

## 📸 Project Demo

![Smart Visitor Token System](docs/images/project_overview.jpg)

The system in action — RFID card tap registers a visitor and displays their token number on the 16×2 LCD.

---

## 📋 Table of Contents

- [About the Project](#about-the-project)
- [Features](#features)
- [Hardware Components](#hardware-components)
- [Circuit Connections](#circuit-connections)
- [Software Requirements](#software-requirements)
- [Installation](#installation)
- [How It Works](#how-it-works)
- [Admin Controls](#admin-controls)
- [File Structure](#file-structure)
- [Contributing](#contributing)
- [License](#license)

---

## 📖 About the Project

The **Smart Visitor Token System** is a low-cost, embedded solution for managing visitors in offices, hospitals, schools, or any public-facing institution. Instead of manual token distribution, visitors simply tap their RFID card/tag and instantly receive an assigned token number shown on the LCD display.

Built using Arduino and common off-the-shelf components, this system is easy to replicate and extend.

---

## ✨ Features

| Feature | Description |
|---|---|
| 🪪 RFID Registration | Tap any RFID card/tag to register and get a token |
| 🔁 Check-in / Check-out | Returning card tap toggles visitor presence status |
| 🖥️ LCD Feedback | 16×2 LCD shows token number and status messages |
| ⌨️ Keypad Admin Menu | Admin can view counts, list visitors, and reset the system |
| 🔐 PIN Protection | Admin menu protected by a 4-digit PIN |
| 🔔 Buzzer Alerts | Audio feedback for successful tap, errors, and exits |
| 💾 Supports 50 Visitors | Tracks up to 50 unique RFID cards in memory |

---

## 🛒 Hardware Components

| Component | Quantity | Description |
|---|---|---|
| Arduino Uno / Nano | 1 | Main microcontroller |
| MFRC522 RFID Module | 1 | 13.56 MHz RFID reader |
| RFID Cards / Tags | As needed | Mifare Classic 1K |
| 16×2 LCD Display | 1 | Parallel interface (HD44780 compatible) |
| 4×4 Matrix Keypad | 1 | Membrane keypad |
| Buzzer | 1 | Active buzzer (5V) |
| Breadboard | 1 | For prototyping |
| Jumper Wires | ~30 | Male-to-male |
| 10kΩ Potentiometer | 1 | LCD contrast control |
| USB Cable | 1 | Arduino power & programming |

---

## 🔌 Circuit Connections

### RFID MFRC522 → Arduino

| MFRC522 Pin | Arduino Pin |
|---|---|
| SDA (SS) | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |
| GND | GND |
| 3.3V | 3.3V ⚠️ |

> ⚠️ **Important:** MFRC522 operates at **3.3V**, not 5V. Connect VCC to the Arduino's 3.3V pin only.

---

### 16×2 LCD → Arduino (4-bit parallel mode)

| LCD Pin | Arduino Pin |
|---|---|
| RS | D2 |
| EN | D3 |
| D4 | D4 |
| D5 | D5 |
| D6 | D6 |
| D7 | D7 |
| VSS | GND |
| VDD | 5V |
| V0 | Potentiometer wiper |
| RW | GND |
| A (Backlight +) | 5V via 220Ω resistor |
| K (Backlight -) | GND |

---

### 4×4 Keypad → Arduino

| Keypad Pin | Arduino Pin |
|---|---|
| Row 0 | A0 |
| Row 1 | A1 |
| Row 2 | A2 |
| Row 3 | A3 |
| Col 0 | A4 |
| Col 1 | A5 |
| Col 2 | D13 (shared with SPI SCK — reconfigure if conflict) |
| Col 3 | D12 |

> 💡 If you encounter SPI conflicts on D12/D13, remap keypad columns to other free digital pins and update the sketch accordingly.

---

### Buzzer → Arduino

| Buzzer Pin | Arduino Pin |
|---|---|
| + (positive) | D8 |
| - (negative) | GND |

---

### Full Schematic

See [`schematics/circuit_diagram.pdf`](schematics/circuit_diagram.pdf) for the full circuit diagram.

---

## 💻 Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (v1.8.x or v2.x)
- Required Libraries (install via Arduino IDE Library Manager):
  - **MFRC522** by Miguel Balboa — `Tools > Manage Libraries > search "MFRC522"`
  - **Keypad** by Mark Stanley & Alexander Brevig — `Tools > Manage Libraries > search "Keypad"`
  - **LiquidCrystal** — built into Arduino IDE (no install needed)

---

## 🚀 Installation

### 1. Clone this repository

```bash
git clone https://github.com/YOUR_USERNAME/smart-visitor-token-system.git
cd smart-visitor-token-system
```

### 2. Install Libraries

Open **Arduino IDE**, go to **Tools → Manage Libraries**, and install:
- `MFRC522`
- `Keypad`

### 3. Open the sketch

Open `src/smart_visitor_token_system.ino` in Arduino IDE.

### 4. Configure Admin PIN (optional)

Edit line 60 in the sketch:
```cpp
#define ADMIN_PIN "1234"   // Change to your preferred PIN
```

### 5. Upload to Arduino

- Connect your Arduino via USB
- Select the correct **Board** and **Port** under `Tools`
- Click **Upload** (→)

### 6. Assemble Hardware

Wire up all components as described in [Circuit Connections](#circuit-connections), power on, and the LCD will display:

```
 SMART VISITOR
  SYSTEM READY
```

---

## ⚙️ How It Works

```
Visitor arrives
      │
      ▼
  Tap RFID Card
      │
      ├──► New card? ──YES──► Assign token number
      │                       Display "WELCOME VISITOR"
      │                       Show token on LCD
      │                       Beep once
      │
      └──► Known card?──YES──► Toggle check-in / check-out
                               Display goodbye or welcome back
                               Double beep on check-out
```

1. **Power on** — System initialises LCD and RFID reader, displays "SYSTEM READY".
2. **Card Tap** — RFID module reads the card's unique ID (UID).
3. **New Visitor** — UID not found in memory → assigns the next token number and stores the UID.
4. **Returning Visitor** — UID found → toggles their presence (check-in / check-out).
5. **Admin Mode** — Press `A` on the keypad, enter the 4-digit PIN to access the admin menu.

---

## 🔐 Admin Controls

Enter admin mode by pressing **`A`** on the keypad and entering your PIN (default: `1234`).

| Key | Action |
|---|---|
| `A` | Show number of active (present) visitors |
| `B` | Reset entire system (clear all visitor records) |
| `C` | Show total registered vs. currently active count |
| `D` | Exit admin menu |

> Press `#` to confirm inputs, `*` to delete a character.

---

## 📁 File Structure

```
smart-visitor-token-system/
│
├── src/
│   └── smart_visitor_token_system.ino   # Main Arduino sketch
│
├── hardware/
│   └── components.md                    # Detailed component specs
│
├── schematics/
│   └── circuit_diagram.pdf              # Full wiring diagram (see docs)
│
├── docs/
│   └── images/
│       └── project_overview.jpg         # Project photo
│
├── libraries/
│   └── README.md                        # Library installation guide
│
├── CONTRIBUTING.md                      # Contribution guidelines
├── LICENSE                              # MIT License
└── README.md                            # This file
```

---

## 🔧 Customisation Ideas

- **EEPROM storage** — persist visitor data across power cycles
- **RTC module** — log timestamps for each visitor tap
- **SD card** — export visitor logs as CSV
- **Servo / relay** — control a gate or door lock on card tap
- **ESP8266 / ESP32** — send visitor data to a web server or Telegram bot

---

## 🤝 Contributing

Contributions are welcome! Please read [`CONTRIBUTING.md`](CONTRIBUTING.md) for guidelines.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m 'Add my feature'`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

## 👤 Author

**[Your Name]**
- GitHub: [@YOUR_USERNAME](https://github.com/YOUR_USERNAME)

---

*Built with ❤️ using Arduino, RFID, and a lot of jumper wires.*
