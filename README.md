# ESP32 Smart Door Lock System

A comprehensive multi-access door lock system built with ESP32, featuring RFID authentication, keypad entry, and Bluetooth remote control capabilities.

## 🔐 Features

- **RFID Authentication**: Unlock door using authorized RFID cards/tags
- **Keypad Access**: 4x4 matrix keypad for PIN-based entry
- **Bluetooth Control**: Remote lock/unlock via Bluetooth commands
- **Auto-Lock**: Automatically locks door after 5 seconds
- **Audio Feedback**: Buzzer provides success/error notifications
- **Visual Indicators**: LED status indication
- **Relay Control**: Controls electronic door lock mechanism

## 🛠️ Hardware Requirements

### Components
- **ESP32 Development Board**
- **MFRC522 RFID Reader Module**
- **4x4 Matrix Keypad**
- **5V Relay Module** (for door lock control)
- **LED** (status indicator)
- **Buzzer** (audio feedback)
- **RFID Cards/Tags**
- **Jumper Wires**
- **Power Supply** (appropriate for your relay/lock)

### Pin Configuration

#### RFID Module (MFRC522)
| RFID Pin | ESP32 Pin |
|----------|-----------|
| SDA/SS   | GPIO 5    |
| RST      | GPIO 27   |
| MOSI     | GPIO 23   |
| MISO     | GPIO 19   |
| SCK      | GPIO 18   |
| 3.3V     | 3.3V      |
| GND      | GND       |

#### Keypad (4x4 Matrix)
| Keypad Pin | ESP32 Pin | Description |
|------------|-----------|-------------|
| Row 1      | GPIO 32   | Row Pin 1   |
| Row 2      | GPIO 33   | Row Pin 2   |
| Row 3      | GPIO 25   | Row Pin 3   |
| Row 4      | GPIO 26   | Row Pin 4   |
| Col 1      | GPIO 12   | Column Pin 1|
| Col 2      | GPIO 13   | Column Pin 2|
| Col 3      | GPIO 22   | Column Pin 3|
| Col 4      | GPIO 21   | Column Pin 4|

#### Output Devices
| Component | ESP32 Pin |
|-----------|-----------|
| Relay     | GPIO 2    |
| LED       | GPIO 4    |
| Buzzer    | GPIO 14   |

## 📚 Required Libraries

Install the following libraries via Arduino IDE Library Manager:

1. **MFRC522** by GithubCommunity
   - For RFID reader functionality
   
2. **Keypad** by Mark Stanley, Alexander Brevig
   - For 4x4 matrix keypad support

3. **BluetoothSerial** (Built-in with ESP32 core)
   - For Bluetooth communication

## 🚀 Installation & Setup

### 1. Install Arduino IDE
Download and install [Arduino IDE](https://www.arduino.cc/en/software) (version 1.8.x or 2.x)

### 2. Install ESP32 Board Support
1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to "Additional Board Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "ESP32" and install **esp32 by Espressif Systems**

### 3. Install Required Libraries
1. Go to **Sketch → Include Library → Manage Libraries**
2. Search and install:
   - MFRC522
   - Keypad

### 4. Configure the Code
Before uploading, customize these settings in `project.ino`:

```cpp
// Change authorized RFID UID (scan your card first to get UID)
const char allowedUID[] = "E3:3C:A1:FB";

// Change password (default: 1234)
const char correctPassword[] = "1234";

// Change Bluetooth device name (default: ESP32_EXAM)
SerialBT.begin("ESP32_EXAM");

// Adjust auto-lock duration (default: 5000ms = 5 seconds)
const unsigned long UNLOCK_DURATION = 5000;
```

### 5. Upload the Code
1. Connect ESP32 to your computer via USB
2. Select **Tools → Board → ESP32 Dev Module** (or your specific ESP32 board)
3. Select the correct **Port**
4. Click **Upload** button

## 🎮 Usage

### RFID Access
1. Hold an authorized RFID card/tag near the reader
2. If authorized, door unlocks with a success beep
3. If unauthorized, error beeps sound

### Keypad Access
1. Enter your PIN using the keypad (default: `1234`)
2. Press `#` to submit
3. Press `*` to clear entry
4. Success: Door unlocks with beep
5. Failure: Error beeps sound

### Bluetooth Control
1. Pair with the ESP32 device (name: `ESP32_EXAM`)
2. Connect using a Bluetooth terminal app
3. Send commands in format: `COMMAND PASSWORD`

**Available Commands:**
- `UNLOCK 1234` - Unlock the door
- `LOCK 1234` - Lock the door immediately

### Auto-Lock Feature
- Door automatically locks 5 seconds after unlocking
- Can be manually locked via Bluetooth before timeout

## 🔊 Audio Feedback

- **Success Beep**: Single 150ms beep (successful unlock)
- **Error Beep**: Two 120ms beeps (access denied/wrong password)

## 📱 Bluetooth Terminal Apps

Recommended apps for testing Bluetooth commands:

**Android:**
- Serial Bluetooth Terminal
- Bluetooth Terminal HC-05

**iOS:**
- BLE Terminal
- LightBlue

## 🔧 Troubleshooting

### RFID Not Working
- Check SPI connections (MOSI, MISO, SCK)
- Verify 3.3V power supply to RFID module
- Ensure RFID module is properly initialized (check Serial Monitor)

### Keypad Not Responding
- Verify all row and column pin connections
- Test individual keys
- Check for loose connections

### Bluetooth Connection Issues
- Ensure ESP32 is powered on
- Check if Bluetooth is enabled on your device
- Try removing and re-pairing the device
- Verify device name in Serial Monitor

### Door Not Unlocking
- Check relay connections
- Verify relay is receiving 5V power
- Test relay independently
- Check if relay is normally open (NO) or normally closed (NC)

## 🔒 Security Considerations

⚠️ **Important Security Notes:**

1. **Change Default Password**: The default password `1234` should be changed immediately
2. **Authorized RFID UIDs**: Update the `allowedUID` with your specific RFID card
3. **Bluetooth Security**: Bluetooth Classic is not encrypted by default; consider:
   - Using BLE with encryption
   - Implementing additional authentication layers
   - Limiting physical range
4. **Physical Security**: Ensure the ESP32 and wiring are in a secure enclosure
5. **Backup Access**: Always maintain a physical key backup

## 📊 System Behavior

```
┌─────────────────────────────────────────────┐
│         ESP32 Smart Lock System             │
├─────────────────────────────────────────────┤
│                                             │
│  RFID Scan ──────► Authorized? ──► Unlock  │
│                         │                   │
│  Keypad Entry ──► Valid PIN? ──► Unlock    │
│                         │                   │
│  Bluetooth Cmd ─► Valid CMD? ──► Lock/Unlock│
│                         │                   │
│                    ┌────▼────┐              │
│                    │ Denied  │              │
│                    │ (Beep)  │              │
│                    └─────────┘              │
│                                             │
│  Auto-Lock Timer: 5 seconds                │
└─────────────────────────────────────────────┘
```

## 🛡️ Getting Your RFID UID

To find your RFID card's UID:

1. Upload the code to ESP32
2. Open **Serial Monitor** (115200 baud)
3. Scan your RFID card
4. The UID will be displayed (format: `XX:XX:XX:XX`)
5. Copy this UID and update the `allowedUID` variable

## 📝 License

This project is open-source and available for educational and personal use.

## 🤝 Contributing

Feel free to fork this project and submit pull requests for improvements!

## 📧 Support

For issues or questions, please open an issue in the repository.

---

**Made with ❤️ using ESP32**

