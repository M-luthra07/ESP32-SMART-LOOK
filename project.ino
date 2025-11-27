#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

// ---------------- RFID PINS ----------------
#define RFID_SS     5
#define RFID_RST    27

// ---------------- OUTPUT PINS ----------------
#define RELAY_PIN   2
#define LED_PIN     4
#define BUZZER_PIN  14

MFRC522 mfrc522(RFID_SS, RFID_RST);

// AUTHORIZED RFID
const char allowedUID[] = "E3:3C:A1:FB";

// PASSWORD
const char correctPassword[] = "1234";
char enteredPassword[10] = "";

// KEYPAD SETUP
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {32, 33, 25, 26};
byte colPins[COLS] = {12, 13, 22, 21};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// TIMER
unsigned long unlockTime = 0;
const unsigned long UNLOCK_DURATION = 5000;

// ---------- Beeps ----------
void beepSuccess() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(150);
  digitalWrite(BUZZER_PIN, LOW);
}

void beepError() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(120);
    digitalWrite(BUZZER_PIN, LOW);
    delay(120);
  }
}

// ---------------- DOOR CONTROL ----------------
void lockDoor(const char* method) {
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  SerialBT.print(F("Door Locked by "));
  SerialBT.println(method);
}

void unlockDoor(const char* method) {
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(LED_PIN, HIGH);
  beepSuccess();
  SerialBT.print(F("DOOR UNLOCKED by "));
  SerialBT.println(method);
  unlockTime = millis();
}

// ---------------- HELPER FUNCTIONS ----------------
char* getUID(MFRC522::Uid uid, char* uidStr) {
  for (byte i = 0; i < uid.size; i++) {
    sprintf(uidStr + i*3, "%02X:", uid.uidByte[i]);
  }
  uidStr[uid.size*3 - 1] = '\0'; // remove last colon
  return uidStr;
}

// -----------------------------------------------------
// SETUP
// -----------------------------------------------------
void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_EXAM");

  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  lockDoor("SYSTEM"); // initial lock
}

// -----------------------------------------------------
// LOOP
// -----------------------------------------------------
void loop() {
  // ---------------- AUTO LOCK ----------------
  if (millis() - unlockTime >= UNLOCK_DURATION && unlockTime != 0) {
    lockDoor("AUTO");
    unlockTime = 0;
  }

  // ---------------- RFID SCAN ----------------
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    char uidStr[20];
    getUID(mfrc522.uid, uidStr);
    if (strcmp(uidStr, allowedUID) == 0) {
      unlockDoor("RFID");
    } else {
      beepError();
      SerialBT.println(F("RFID DENIED"));
    }
    mfrc522.PICC_HaltA();
  }

  // ---------------- KEYPAD INPUT ----------------
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      if (strcmp(enteredPassword, correctPassword) == 0) {
        unlockDoor("KEYPAD");
      } else {
        beepError();
        SerialBT.println(F("WRONG PASSWORD"));
      }
      enteredPassword[0] = '\0';
    } else if (key == '*') {
      enteredPassword[0] = '\0';
    } else {
      int len = strlen(enteredPassword);
      if (len < 9) enteredPassword[len] = key, enteredPassword[len+1] = '\0';
    }
  }

  // ---------------- BLUETOOTH COMMAND ----------------
  if (SerialBT.available()) {
    char btInput[25];
    int len = SerialBT.readBytesUntil('\n', btInput, sizeof(btInput)-1);
    btInput[len] = '\0';

    // Parse command and password
    char* cmd = strtok(btInput, " ");
    char* pass = strtok(NULL, " ");

    if (cmd && pass && strcmp(pass, correctPassword) == 0) {
      if (strcasecmp(cmd, "UNLOCK") == 0) {
        unlockDoor("BLUETOOTH");
      } else if (strcasecmp(cmd, "LOCK") == 0) {
        lockDoor("BLUETOOTH");
      } else {
        SerialBT.println(F("INVALID COMMAND"));
      }
    } else {
      SerialBT.println(F("WRONG PASSWORD OR INVALID FORMAT"));
    }
  }
}

