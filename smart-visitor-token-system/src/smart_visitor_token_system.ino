/*
 * =====================================================================
 *  SMART VISITOR TOKEN SYSTEM
 * =====================================================================
 *  Description : RFID-based smart visitor token management system.
 *                Visitors tap an RFID card to register and receive a
 *                token number displayed on an LCD. Admin can manage
 *                tokens via a 4x4 keypad.
 *
 *  Hardware    : Arduino Uno/Nano
 *                MFRC522 RFID Module
 *                16x2 LCD Display (Parallel)
 *                4x4 Matrix Keypad
 *                Buzzer (optional)
 *
 *  Author      : [Your Name]
 *  Date        : November 2026
 *  Version     : 1.0.0
 * =====================================================================
 *
 *  Libraries Required:
 *    - MFRC522   : https://github.com/miguelbalboa/rfid
 *    - LiquidCrystal (built-in Arduino IDE)
 *    - Keypad    : https://github.com/Chris--A/Keypad
 *
 * =====================================================================
 */

#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <Keypad.h>

// -------------------------------------------------------
// Pin Definitions
// -------------------------------------------------------

// RFID MFRC522 Pins (SPI)
#define RST_PIN   9
#define SS_PIN    10

// LCD Pins (Parallel 4-bit mode)
// RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

// Buzzer Pin
#define BUZZER_PIN 8

// -------------------------------------------------------
// Keypad Configuration (4x4)
// -------------------------------------------------------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Connect ROW0–ROW3 and COL0–COL3 to these Arduino pins
byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {A4, A5, 13, 12};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// -------------------------------------------------------
// RFID
// -------------------------------------------------------
MFRC522 mfrc522(SS_PIN, RST_PIN);

// -------------------------------------------------------
// System State
// -------------------------------------------------------
#define MAX_VISITORS   50
#define ADMIN_PIN      "1234"   // Change this to your admin PIN

struct Visitor {
  byte uid[4];
  int  tokenNumber;
  bool isPresent;
};

Visitor visitors[MAX_VISITORS];
int visitorCount  = 0;
int tokenCounter  = 1;
bool adminMode    = false;

// -------------------------------------------------------
// Utility: Beep
// -------------------------------------------------------
void beep(int durationMs = 100) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER_PIN, LOW);
}

void doubleBeep() {
  beep(80);
  delay(80);
  beep(80);
}

void errorBeep() {
  beep(500);
}

// -------------------------------------------------------
// Utility: UID comparison
// -------------------------------------------------------
bool uidMatch(byte* a, byte* b) {
  for (byte i = 0; i < 4; i++) {
    if (a[i] != b[i]) return false;
  }
  return true;
}

// -------------------------------------------------------
// Utility: UID to string
// -------------------------------------------------------
String uidToString(byte* uid) {
  String result = "";
  for (byte i = 0; i < 4; i++) {
    if (uid[i] < 0x10) result += "0";
    result += String(uid[i], HEX);
    if (i < 3) result += ":";
  }
  result.toUpperCase();
  return result;
}

// -------------------------------------------------------
// Find visitor index by UID (-1 if not found)
// -------------------------------------------------------
int findVisitor(byte* uid) {
  for (int i = 0; i < visitorCount; i++) {
    if (uidMatch(visitors[i].uid, uid)) return i;
  }
  return -1;
}

// -------------------------------------------------------
// Register new visitor & assign token
// -------------------------------------------------------
void registerVisitor(byte* uid) {
  if (visitorCount >= MAX_VISITORS) {
    lcd.clear();
    lcd.print("  SYSTEM FULL!  ");
    lcd.setCursor(0, 1);
    lcd.print(" Max 50 visitors");
    errorBeep();
    delay(2000);
    return;
  }

  for (byte i = 0; i < 4; i++) {
    visitors[visitorCount].uid[i] = uid[i];
  }
  visitors[visitorCount].tokenNumber = tokenCounter;
  visitors[visitorCount].isPresent   = true;
  visitorCount++;

  lcd.clear();
  lcd.print(" WELCOME VISITOR");
  lcd.setCursor(0, 1);
  lcd.print("  TOKEN NO: ");
  lcd.print(tokenCounter);

  beep(200);
  tokenCounter++;
  delay(3000);
}

// -------------------------------------------------------
// Handle returning visitor (check-out)
// -------------------------------------------------------
void handleReturningVisitor(int idx) {
  if (visitors[idx].isPresent) {
    visitors[idx].isPresent = false;
    lcd.clear();
    lcd.print(" GOODBYE! TOKEN ");
    lcd.setCursor(0, 1);
    lcd.print("  #");
    lcd.print(visitors[idx].tokenNumber);
    lcd.print(" CHECKED OUT");
    doubleBeep();
  } else {
    visitors[idx].isPresent = true;
    lcd.clear();
    lcd.print(" WELCOME BACK!  ");
    lcd.setCursor(0, 1);
    lcd.print("  TOKEN NO: ");
    lcd.print(visitors[idx].tokenNumber);
    beep(150);
  }
  delay(2500);
}

// -------------------------------------------------------
// Admin Mode
// -------------------------------------------------------
String readKeypadString(int maxLen = 4) {
  String input = "";
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);

  while ((int)input.length() < maxLen) {
    char key = keypad.getKey();
    if (key) {
      if (key == '#') break;         // confirm
      if (key == '*') {              // backspace
        if (input.length() > 0) {
          input.remove(input.length() - 1);
          lcd.setCursor(input.length(), 1);
          lcd.print(' ');
          lcd.setCursor(input.length(), 1);
        }
      } else {
        input += key;
        lcd.print('*');
      }
    }
  }
  return input;
}

void showAdminMenu() {
  lcd.clear();
  lcd.print("A:List  B:Reset ");
  lcd.setCursor(0, 1);
  lcd.print("C:Count D:Exit  ");
}

void adminMenu() {
  showAdminMenu();
  unsigned long timeout = millis() + 15000UL;

  while (millis() < timeout) {
    char key = keypad.getKey();
    if (!key) continue;
    timeout = millis() + 15000UL; // reset timeout

    if (key == 'A') {
      // List active visitors
      lcd.clear();
      lcd.print("Active Visitors:");
      lcd.setCursor(0, 1);
      int active = 0;
      for (int i = 0; i < visitorCount; i++) {
        if (visitors[i].isPresent) active++;
      }
      lcd.print("Count: ");
      lcd.print(active);
      delay(3000);
      showAdminMenu();

    } else if (key == 'B') {
      // Reset system
      lcd.clear();
      lcd.print("RESET? Press #  ");
      lcd.setCursor(0, 1);
      lcd.print("* to cancel     ");
      char confirm = 0;
      while (!confirm) confirm = keypad.getKey();
      if (confirm == '#') {
        visitorCount  = 0;
        tokenCounter  = 1;
        lcd.clear();
        lcd.print("  SYSTEM RESET  ");
        lcd.setCursor(0, 1);
        lcd.print("   COMPLETE!    ");
        beep(300);
        delay(2000);
      }
      showAdminMenu();

    } else if (key == 'C') {
      // Show counts
      lcd.clear();
      lcd.print("Total: ");
      lcd.print(visitorCount);
      int active = 0;
      for (int i = 0; i < visitorCount; i++) {
        if (visitors[i].isPresent) active++;
      }
      lcd.setCursor(0, 1);
      lcd.print("Active: ");
      lcd.print(active);
      delay(3000);
      showAdminMenu();

    } else if (key == 'D') {
      break;
    }
  }

  adminMode = false;
  lcd.clear();
  lcd.print(" SMART VISITOR  ");
  lcd.setCursor(0, 1);
  lcd.print("  SYSTEM READY  ");
}

// -------------------------------------------------------
// Setup
// -------------------------------------------------------
void setup() {
  Serial.begin(9600);

  // LCD
  lcd.begin(16, 2);
  lcd.print(" SMART VISITOR  ");
  lcd.setCursor(0, 1);
  lcd.print("  TOKEN SYSTEM  ");
  delay(2000);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // SPI + RFID
  SPI.begin();
  mfrc522.PCD_Init();

  beep(100);

  lcd.clear();
  lcd.print(" SMART VISITOR  ");
  lcd.setCursor(0, 1);
  lcd.print("  SYSTEM READY  ");

  Serial.println("=== Smart Visitor Token System ===");
  Serial.println("Tap RFID card to register/check-in.");
  Serial.println("Press 'A' on keypad for admin menu.");
}

// -------------------------------------------------------
// Loop
// -------------------------------------------------------
void loop() {
  // --- Check keypad for admin access ---
  char key = keypad.getKey();
  if (key == 'A' && !adminMode) {
    lcd.clear();
    lcd.print("ADMIN PIN:      ");
    lcd.setCursor(0, 1);
    String pin = readKeypadString(4);
    if (pin == ADMIN_PIN) {
      adminMode = true;
      beep(100);
      adminMenu();
    } else {
      lcd.clear();
      lcd.print("  WRONG PIN!    ");
      lcd.setCursor(0, 1);
      lcd.print("  ACCESS DENIED ");
      errorBeep();
      delay(2000);
      lcd.clear();
      lcd.print(" SMART VISITOR  ");
      lcd.setCursor(0, 1);
      lcd.print("  SYSTEM READY  ");
    }
    return;
  }

  // --- Check for RFID card ---
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial())   return;

  byte* uid = mfrc522.uid.uidByte;
  String uidStr = uidToString(uid);
  Serial.print("Card UID: ");
  Serial.println(uidStr);

  int idx = findVisitor(uid);

  if (idx == -1) {
    registerVisitor(uid);
  } else {
    handleReturningVisitor(idx);
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  // Return to idle
  lcd.clear();
  lcd.print(" SMART VISITOR  ");
  lcd.setCursor(0, 1);
  lcd.print("  SYSTEM READY  ");
}
