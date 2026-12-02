# Required Libraries

This project depends on the following Arduino libraries. Install them through **Arduino IDE → Tools → Manage Libraries**.

---

## 1. MFRC522

| Field | Info |
|---|---|
| **Library Name** | MFRC522 |
| **Author** | Miguel Balboa |
| **Version** | 1.4.x or later |
| **GitHub** | https://github.com/miguelbalboa/rfid |

**Install via Library Manager:**
```
Tools → Manage Libraries → Search: "MFRC522" → Install
```

---

## 2. Keypad

| Field | Info |
|---|---|
| **Library Name** | Keypad |
| **Authors** | Mark Stanley, Alexander Brevig |
| **Version** | 3.1.x or later |
| **GitHub** | https://github.com/Chris--A/Keypad |

**Install via Library Manager:**
```
Tools → Manage Libraries → Search: "Keypad" → Install
```

---

## 3. LiquidCrystal (Built-in)

| Field | Info |
|---|---|
| **Library Name** | LiquidCrystal |
| **Author** | Arduino |
| **Status** | Pre-installed with Arduino IDE |

No installation needed — included with Arduino IDE by default.

---

## 4. SPI (Built-in)

| Field | Info |
|---|---|
| **Library Name** | SPI |
| **Status** | Pre-installed with Arduino IDE |

Used internally by the MFRC522 library for SPI communication.

---

## Manual Installation (Alternative)

If Library Manager is unavailable:

1. Download the `.zip` from each library's GitHub page.
2. In Arduino IDE: **Sketch → Include Library → Add .ZIP Library...**
3. Select the downloaded `.zip` file.
4. Restart Arduino IDE.
