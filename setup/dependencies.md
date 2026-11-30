# AgriMonitor System Dependencies

## 1. Overview

This document identifies the software, libraries, development
tools, and external services required to configure, develop,
and operate the AgriMonitor system.

## 2. Development Tools

| Software | Purpose |
|---|---|
| Arduino IDE | ESP32 firmware development and uploading |
| Visual Studio Code | Web application development |
| GitHub | Source code management and version control |
| Web Browser | Accessing and testing the web dashboard |
| Firebase Console | Database and authentication management |

## 3. ESP32 Board Package

- Board Package: esp32 by Espressif Systems
- Target Device: ESP32 Development Board
- Programming Language: C/C++
- Serial Baud Rate: 115200

## 4. Arduino Libraries

| Library | Purpose | Installation |
|---|---|---|
| WiFi.h | Wireless network connectivity | ESP32 board package |
| WiFiManager.h | Wi-Fi configuration portal | Arduino Library Manager |
| WebServer.h | Local HTTP web server | ESP32 board package |
| WiFiClientSecure.h | Secure TLS communication | ESP32 board package |
| FirebaseClient.h | Firebase authentication and database communication | Arduino Library Manager |
| time.h | Network time synchronization | Included with the toolchain |

## 5. Web Application Technologies

- HTML5: Web application structure
- CSS3: User interface design and responsive layout
- JavaScript: Application functionality and data processing
- Firebase JavaScript SDK: Firebase service integration

## 6. External Services

### Firebase Authentication

Provides authentication for authorized system access.

### Firebase Realtime Database

Stores and distributes the latest irrigation sensor readings.

### GitHub Pages

Hosts the AgriMonitor web application.

### Network Time Protocol (NTP)

Synchronizes the ESP32 system clock for TLS certificate
verification.

NTP servers used:

- time.google.com
- pool.ntp.org

## 7. Hardware Requirements

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- YF-S201 Water Flow Sensor
- 4-Channel HV/LV Logic Level Converter
- Breadboards and Jumper Wires
- Compatible Charger or Power Adapter
- Water Container and Hose

## 8. Network Requirements

- 2.4 GHz Wi-Fi network
- Internet connection for Firebase communication
- Internet-enabled device for remote dashboard access
- Local network access for the ESP32 HTTP server

## 9. Security Requirements

- Valid Firebase device authentication credentials
- Proper Firebase Realtime Database Security Rules
- TLS Root CA certificates
- Secure Wi-Fi configuration
- Protection of private credentials and passwords

## 10. Dependency Version Information

The exact installed versions of the Arduino IDE, ESP32
board package, Arduino libraries, and Firebase JavaScript
SDK must be verified from the development environment
and application source code.

## 11. Related Files

- firmware/AgriMonitor/AgriMonitor.ino
- hardware/pin-configuration.md
- hardware/wiring-guide.md
- database/database-structure.md
- database/database.rules.json
- firebase.js
- script.js
