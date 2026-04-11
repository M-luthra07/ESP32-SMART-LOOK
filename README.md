
# 🔐 ESP32 Smart Door Lock System

A multi-authentication smart door lock system built using **ESP32**, supporting **RFID, Keypad, and Bluetooth access** for enhanced security.

---

## 🚀 Features

- 🔓 RFID-based access (UID verification)
- 🔢 Keypad password authentication
- 📱 Bluetooth lock/unlock commands
- ⏱ Auto-lock after 5 seconds
- 🔔 Buzzer feedback (success/error)
- 💡 LED status indicator

---

## 🛠️ Tech Stack

- ESP32
- Arduino IDE (Embedded C)
- MFRC522 RFID Module
- Keypad Library
- Bluetooth Serial Communication

---

## 🔌 Pin Configuration

| Component | ESP32 Pin |
|----------|----------|
| RFID SS  | 5        |
| RFID RST | 27       |
| Relay    | 2        |
| LED      | 4        |
| Buzzer   | 14       |
| Keypad Rows | 32, 33, 25, 26 |
| Keypad Columns | 12, 13, 22, 21 |

---


---

## 🔑 Authentication Methods

### 📡 RFID Access
- Authorized UID:E3:3C:A1:FB

---

### 🔢 Keypad Access
- Default Password:1234
-  `#` → Submit  
- `*` → Clear  

---

### 📱 Bluetooth Access
- Device Name:ESP32_EXAM
  - Commands:UNLOCK 1234 , LOCK 1234


---

## ⚙️ How It Works

1. System starts in a **locked state**
2. Waits for input from:
   - RFID card
   - Keypad
   - Bluetooth
3. If authentication is successful:
   - Door unlocks
   - Timer starts
4. After 5 seconds:
   - Door locks automatically

---

## 🔔 Feedback System

| Action              | Response              |
|-------------------|---------------------|
| Successful Access | Single Beep + LED ON |
| Failed Access     | Double Beep         |

---

## 📂 Libraries Used

- SPI.h
- MFRC522.h
- Keypad.h
- BluetoothSerial.h

---

## 🔮 Future Improvements

- 📱 Mobile App Integration
- ☁️ Cloud-based access logs
- 🔐 Fingerprint authentication
- 📊 Analytics dashboard

---

## 👨‍💻 Author

**Manya Luthra**  
AIML Student | IoT Enthusiast  

---

## ⭐ Support

If you like this project, consider giving it a ⭐ on GitHub!
