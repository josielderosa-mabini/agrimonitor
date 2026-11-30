# AgriMonitor Wi-Fi and Communication Configuration

## 1. Overview

AgriMonitor uses wireless network communication to transmit
irrigation sensor readings from the ESP32 to Firebase
Realtime Database and make the data available through
a web-based monitoring dashboard.

The system uses WiFiManager for flexible network configuration
without requiring Wi-Fi credentials to be hardcoded
in the firmware.

## 2. Network Requirements

- 2.4 GHz Wi-Fi network
- Stable internet connection
- Compatible wireless router or mobile hotspot
- Internet-enabled monitoring device
- Authorized Firebase account

## 3. WiFiManager Configuration

| Parameter | Configuration |
|---|---|
| Wi-Fi Mode | Station Mode (WIFI_STA) |
| Configuration Library | WiFiManager |
| Access Point Name | AgriMonitor-Setup |
| Access Point Password | Configured privately |
| Connection Timeout | 20 seconds |
| Configuration Portal Timeout | 180 seconds |
| Automatic Reconnection | Enabled |
| IP Address Assignment | Dynamic |

Actual network credentials and access point passwords
are excluded from the public repository.

## 4. Initial Network Configuration

1. Power on the ESP32.
2. Wait for the device to search for a saved Wi-Fi network.
3. If no saved network is available or the connection fails,
   the WiFiManager configuration portal is activated.
4. Connect a phone or computer to AgriMonitor-Setup.
5. Enter the configured access point password.
6. Open the WiFiManager configuration portal.
7. Select the preferred 2.4 GHz Wi-Fi network.
8. Enter the Wi-Fi password.
9. Save the network configuration.
10. Wait for the ESP32 to establish a connection.

The saved network configuration allows the ESP32 to
reconnect without requiring manual configuration
during every startup.

## 5. Communication Protocols

| Protocol | Purpose |
|---|---|
| Wi-Fi | Wireless network connectivity |
| HTTPS | Secure communication with Firebase |
| TLS | Server certificate verification and encrypted communication |
| HTTP | Local ESP32 web server communication |
| NTP | System clock synchronization |
| JSON | Sensor data representation and exchange |

## 6. Cloud Communication

The ESP32 communicates with Firebase Realtime Database
through the FirebaseClient library.

The device uses Firebase Email/Password Authentication
to obtain authorized access to the database.

| Parameter | Configuration |
|---|---|
| Cloud Platform | Firebase |
| Database Type | Realtime Database |
| Database Region | asia-southeast1 |
| Database Node | /sensorData |
| Authentication | Email and Password |
| Sensor Reading Interval | 1 second |
| Cloud Upload Interval | 5 seconds |
| Data Format | JSON |
| TLS Verification | Enabled |

Sensor readings are uploaded when the ESP32 has an active
Wi-Fi connection, Firebase authentication is ready, and
no previous upload is pending.

## 7. System Communication Flow

1. The HC-SR04 measures the distance to the water surface.
2. The YF-S201 detects water flow through pulse signals.
3. The ESP32 processes the collected sensor readings.
4. The ESP32 calculates the water level percentage,
   flow rate, and accumulated water volume.
5. The processed readings are converted into JSON format.
6. The ESP32 uploads the readings to Firebase through
   a secure internet connection.
7. The web application retrieves the latest sensor data.
8. The dashboard displays monitoring information and alerts.

## 8. Local Communication

The ESP32 includes a local HTTP web server for device
status verification and sensor data access.

| Parameter | Configuration |
|---|---|
| Server Library | WebServer.h |
| Server Port | 80 |
| Communication Protocol | HTTP |
| Root Endpoint | / |
| Sensor Data Endpoint | /data |
| Sensor Response Format | JSON |

The local server can be accessed through the ESP32 IP
address when the monitoring device is connected to
the same accessible local network.

The local server does not provide application-level
authentication and must not be exposed directly to
the public internet.

## 9. Time Synchronization

The ESP32 synchronizes its system clock before establishing
secure Firebase communication.

NTP servers:

- time.google.com
- pool.ntp.org

Time synchronization supports TLS certificate verification.

Firebase server timestamps are used to identify the latest
sensor data upload.

## 10. Connection Recovery

The ESP32 uses automatic Wi-Fi reconnection to recover
from temporary network interruptions.

If the initial Wi-Fi connection and configuration process
fails, the firmware restarts the ESP32.

If time synchronization fails during startup, the device
also restarts.

Firebase authentication is maintained through the
FirebaseClient application loop.

Cloud uploads are performed only when the required
connection and authentication conditions are satisfied.

## 11. Communication Security

The system implements the following security measures:

- Firebase Email/Password Authentication
- Restricted Firebase Realtime Database Security Rules
- TLS Root CA certificate verification
- Authorized device account write permissions
- Password-protected WiFiManager configuration portal
- Exclusion of private credentials from public source code

The repository contains configuration placeholders instead
of actual authentication passwords.

## 12. Communication Limitations

- Remote monitoring requires an internet connection.
- Network interruptions may delay Firebase updates.
- Local HTTP access is limited to reachable local networks.
- The current firmware does not implement permanent
  offline storage of sensor readings.
- Actual update timing may vary depending on network
  conditions and Firebase response time.

## 13. Related Files

- firmware/AgriMonitor/AgriMonitor.ino
- setup/dependencies.md
- setup/installation-guide.md
- database/database-structure.md
- database/database.rules.json
- firebase.js
- script.js
