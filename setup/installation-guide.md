# AgriMonitor Installation Guide

## 1. Introduction

This guide provides step-by-step instructions for installing,
configuring, and operating the AgriMonitor IoT-Based
Irrigation Water Level and Flow Monitoring System.

## 2. Prerequisites

Before installation, prepare the following:

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- YF-S201 Water Flow Sensor
- 4-Channel HV/LV Logic Level Converter
- Breadboards and Jumper Wires
- USB Data Cable for Programming
- Compatible Charger or Power Adapter
- Computer with Arduino IDE
- Internet Connection
- 2.4 GHz Wi-Fi Network
- Firebase Account

## 3. Obtain the Source Code

1. Open the AgriMonitor GitHub repository:

   https://github.com/josielderosa-mabini/agrimonitor

2. Click the Code button.
3. Select Download ZIP or clone the repository using Git.
4. Extract the downloaded files to a local folder.

## 4. Arduino IDE Configuration

1. Install and open Arduino IDE.
2. Open the Boards Manager.
3. Search for esp32 by Espressif Systems.
4. Install the ESP32 board package.
5. Open the Library Manager.
6. Install the following libraries:

   - WiFiManager by tzapu
   - FirebaseClient by Mobizt

7. Select the appropriate ESP32 development board.

Refer to setup/dependencies.md for additional requirements.

## 5. Hardware Assembly

1. Disconnect the ESP32 from the power supply.
2. Connect the HC-SR04 ultrasonic sensor.
3. Connect the YF-S201 water flow sensor.
4. Install the logic level converter for voltage compatibility.
5. Ensure that all components share a common ground.
6. Verify the wiring before connecting the power supply.

Refer to:

- hardware/pin-configuration.md
- hardware/wiring-guide.md

## 6. Firebase Configuration

1. Open the Firebase Console.
2. Create or access an authorized Firebase project.
3. Enable Email/Password authentication.
4. Create an authorized device authentication account.
5. Configure Firebase Realtime Database.
6. Obtain the Firebase Web API Key and Database URL.
7. Obtain the UID of the authorized device account.
8. Configure the database security rules using the provided
   rules template.
9. Replace the device UID placeholder with the actual
   authorized device UID before publishing the rules.

Refer to:

- database/database-structure.md
- database/database.rules.json

Do not enable unrestricted public database access.

## 7. Firmware Configuration

1. Open the following file in Arduino IDE:

   firmware/AgriMonitor/AgriMonitor.ino

2. Replace the configuration placeholders with authorized
   credentials in a local copy of the firmware:

   - YOUR_AP_PASSWORD
   - YOUR_FIREBASE_API_KEY
   - YOUR_EMAIL
   - YOUR_PASSWORD

3. Configure the Firebase Database URL if using a different
   Firebase project.
4. Retain the TLS Root CA certificates.
5. Verify the GPIO pin assignments and calibration values.
6. Save the configured firmware locally.

Never upload actual passwords or private credentials
to a public GitHub repository.

## 8. Upload the Firmware

1. Connect the ESP32 to the computer using a USB data cable.
2. Select the appropriate board in Arduino IDE.
3. Select the correct COM port.
4. Click Verify to compile the firmware.
5. Click Upload.
6. Wait until the upload is completed.
7. Open the Serial Monitor.
8. Set the baud rate to 115200.

## 9. Wi-Fi Configuration

1. Power on the ESP32.
2. Allow the device to connect to its saved Wi-Fi network.
3. If no saved connection is available, connect a phone
   or computer to the AgriMonitor-Setup access point.
4. Enter the configured access point password.
5. Open the WiFiManager configuration portal.
6. Select an available 2.4 GHz Wi-Fi network.
7. Enter the network password.
8. Save the configuration.
9. Wait for the ESP32 to establish an internet connection.

## 10. Web Application Setup

The AgriMonitor web application uses HTML, CSS, JavaScript,
and Firebase services.

For the existing deployed application, open:

https://josielderosa-mabini.github.io/agrimonitor/index.html

For a separate deployment:

1. Open the web application files.
2. Configure firebase.js using the authorized Firebase
   project configuration.
3. Ensure that Firebase Authentication and Realtime Database
   are properly configured.
4. Upload the web application files to a GitHub repository.
5. Open the repository Settings.
6. Navigate to the Pages section.
7. Select Deploy from a branch as the deployment source.
8. Select the main branch and root folder.
9. Save the configuration and wait for deployment.
10. Open the generated GitHub Pages URL.
11. Verify that the dashboard can retrieve sensor data
    from Firebase.

## 11. System Operation

1. Connect the ESP32 to a compatible charger or power adapter.
2. Wait for the ESP32 to establish a Wi-Fi connection.
3. Allow the device to synchronize its system clock.
4. Wait for Firebase Authentication to complete.
5. Open the AgriMonitor web application.
6. Sign in using an authorized account when required.
7. Access the monitoring dashboard.
8. Observe the water level and water flow readings.
9. Check the monitoring history and alert notifications.

The system reads sensor measurements every second and
uploads the latest available readings to Firebase every
five seconds when connected and authenticated.

## 12. Local Web Server Access

The ESP32 provides a local HTTP web server for checking
device availability and accessing sensor readings.

To access the local web server:

1. Connect the ESP32 and the monitoring device to the
   same local network.
2. Open the Arduino IDE Serial Monitor.
3. Identify the IP address assigned to the ESP32.
4. Enter the IP address in a web browser.

Available endpoints:

| Endpoint | Description |
|---|---|
| / | Displays the ESP32 online status |
| /data | Returns the current sensor readings in JSON format |

Example:

- http://ESP32_IP_ADDRESS/
- http://ESP32_IP_ADDRESS/data

The actual IP address depends on the connected network.

The local HTTP server is intended for local network testing
and should not be directly exposed to the public internet.

## 13. System Verification

After installation, perform the following checks:

| Test | Expected Result |
|---|---|
| Power Supply | ESP32 powers on successfully |
| Wi-Fi Connection | ESP32 connects to the configured network |
| Time Synchronization | ESP32 obtains the current system time |
| Firebase Authentication | Device authentication is successful |
| Ultrasonic Sensor | Water level changes according to water distance |
| Water Flow Sensor | Flow rate changes when water passes through the sensor |
| Firebase Upload | Sensor data is uploaded every 5 seconds under normal conditions |
| Web Dashboard | Latest sensor readings are displayed |
| Local Web Server | Device status and JSON data are accessible |
| Alert Monitoring | Alerts appear when configured conditions are met |

## 14. Troubleshooting

### ESP32 Does Not Power On

- Check the charger or power adapter.
- Check the power cable and connections.
- Verify that the power supply is compatible with the ESP32.

### Firmware Upload Failed

- Check the USB data cable.
- Verify the selected ESP32 board.
- Select the correct COM port.
- Close applications that may be using the serial port.
- Reconnect the ESP32 and attempt the upload again.

### Wi-Fi Connection Failed

- Verify that the network supports 2.4 GHz Wi-Fi.
- Check the network name and password.
- Ensure that the ESP32 is within Wi-Fi coverage.
- Restart the device and check the configuration portal.

### Firebase Connection Failed

- Check the internet connection.
- Verify the Firebase API Key and Database URL.
- Verify the device authentication credentials.
- Check the authorized device UID in the database rules.
- Ensure that system time synchronization is successful.
- Check the TLS Root CA certificates.
- Review the error messages in the Serial Monitor.

### Incorrect Water Level Reading

- Check the HC-SR04 wiring connections.
- Verify the TRIG and ECHO pin assignments.
- Ensure that the sensor is positioned above the water.
- Remove obstructions between the sensor and water surface.
- Verify the empty and full distance calibration values.

### Water Flow Reading Remains Zero

- Check the YF-S201 wiring connections.
- Verify the power supply and common ground.
- Check the logic level converter connections.
- Verify that water is passing through the sensor.
- Check the installation direction of the flow sensor.
- Verify the GPIO pin assignment and calibration values.

### Dashboard Does Not Display Updated Data

- Check the internet connection.
- Verify the Firebase configuration in firebase.js.
- Check the Firebase Authentication status.
- Verify the database read permissions.
- Check whether the sensorData node is being updated.
- Refresh the web application.
- Review the browser console for errors.

## 15. Security Precautions

- Do not expose actual Wi-Fi passwords.
- Do not publish Firebase authentication passwords.
- Do not upload private keys or service account credentials.
- Maintain restricted Firebase Database Security Rules.
- Use authorized accounts for system access.
- Retain TLS certificate verification.
- Keep sensitive configuration files outside public repositories.
- Do not expose the local ESP32 HTTP server to the internet.

## 16. System Limitations

- The system requires a stable power supply.
- Remote monitoring requires an internet connection.
- Sensor accuracy depends on proper installation and calibration.
- Firebase updates may be delayed during network interruptions.
- The current sensorData node stores the latest sensor readings
  rather than a permanent historical record.
- The current prototype does not include a water pump.
- Automatic irrigation control is not implemented.
- The system is designed as a monitoring and alert prototype
  for small-scale agricultural applications.

## 17. System Shutdown

1. Disconnect the ESP32 from its power supply.
2. Stop the water supply passing through the flow sensor.
3. Check the hardware for water leaks.
4. Keep electronic components in a dry and safe location.

The accumulated water volume stored in the ESP32 memory
resets when the device restarts.

## 18. Related Documentation

For additional technical information, refer to:

- setup/dependencies.md
- hardware/pin-configuration.md
- hardware/wiring-guide.md
- database/database-structure.md
- database/database.rules.json
- firmware/AgriMonitor/AgriMonitor.ino
- README.md

## 19. Conclusion

Following this installation guide allows authorized users
and developers to configure and operate the AgriMonitor
prototype.

The system integrates ESP32-based sensor monitoring,
wireless communication, Firebase cloud services, and a
web-based dashboard to support irrigation water level
and flow monitoring for small-scale farms.
