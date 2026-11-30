# AgriMonitor

### Development of an IoT-Based Irrigation Water Level and Flow Monitoring System with Web-Based Alerts for Small-Scale Farms

![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Database](https://img.shields.io/badge/Database-Firebase-orange)
![Application](https://img.shields.io/badge/Application-Web-green)
![Status](https://img.shields.io/badge/Status-Prototype-yellow)

## 1. Project Overview

AgriMonitor is an Internet of Things (IoT) based irrigation
monitoring system designed to help small-scale farmers
monitor water levels and water flow through a web-based
application.

The system integrates an ESP32 microcontroller, an ultrasonic
sensor, a water flow sensor, wireless communication, and
Firebase Realtime Database to provide updated irrigation
monitoring information and web-based alerts.

The project aims to reduce dependence on manual monitoring
and support more efficient irrigation water management.

## 2. Project Information

| Information | Details |
|---|---|
| System Name | AgriMonitor |
| Project Classification | Internet of Things (IoT) |
| Priority Area | Agriculture |
| Sustainable Development Goal | SDG 2 - Zero Hunger |
| Institution | Mabini Colleges, Inc. |
| Program | Bachelor of Science in Computer Science |
| System Status | Working Prototype |

## 3. System Objectives

- Monitor irrigation water levels using an ultrasonic sensor.
- Measure water flow using a water flow sensor.
- Calculate accumulated water volume.
- Transmit sensor readings through wireless communication.
- Display updated monitoring information through a web dashboard.
- Provide web-based alerts for identified irrigation conditions.
- Support convenient monitoring for small-scale farmers.

## 4. Major System Features

### Water Level Monitoring

Measures the distance between the ultrasonic sensor and
the water surface and converts the measurement into a
water level percentage.

### Water Flow Monitoring

Measures the rate of water passing through the YF-S201
water flow sensor in liters per minute.

### Water Volume Monitoring

Calculates the accumulated volume of water passing through
the flow sensor during device operation.

### Web-Based Dashboard

Provides a centralized interface for displaying irrigation
monitoring information.

### Monitoring History

Provides a visual representation of recent monitoring
readings through the web application.

### Web-Based Alerts

Displays notifications based on configured water level
and water flow conditions.

### Wireless Configuration

Uses WiFiManager to configure network connectivity without
hardcoding the Wi-Fi network credentials.

### Cloud Data Integration

Uses Firebase Realtime Database to make the latest sensor
readings available through the web application.

## 5. Hardware Components

| Component | Function |
|---|---|
| ESP32 Development Board | Main processing and communication device |
| HC-SR04 Ultrasonic Sensor | Water level measurement |
| YF-S201 Water Flow Sensor | Water flow and volume measurement |
| 4-Channel HV/LV Logic Level Converter | Signal voltage compatibility |
| Breadboards | Hardware circuit connections |
| Jumper Wires | Electrical connections |
| USB Cable | Programming and power connection |
| Compatible Charger | Independent device power supply |
| Water Container | Prototype water storage |
| PVC Hose | Water flow passage |

## 6. Software and Technologies

| Technology | Purpose |
|---|---|
| Arduino IDE | Firmware development and uploading |
| C/C++ | ESP32 programming |
| HTML | Web application structure |
| CSS | Web application design |
| JavaScript | Web application functionality |
| WiFiManager | Wireless network configuration |
| FirebaseClient | ESP32 and Firebase communication |
| Firebase Authentication | Account and device authentication |
| Firebase Realtime Database | Cloud-based sensor data storage |
| GitHub | Source code management |
| GitHub Pages | Web application deployment |
| Visual Studio Code | Web application development |

## 7. System Architecture

The system follows an IoT-based architecture consisting
of sensing, processing, communication, cloud storage,
and application components.

    HC-SR04 Ultrasonic Sensor
                |
                v
              ESP32 <--- YF-S201 Water Flow Sensor
                |
                v
         Wi-Fi / Internet
                |
                v
     Firebase Realtime Database
                |
                v
       AgriMonitor Web Application
                |
                v
      Monitoring Dashboard and Alerts
                |
                v
               User

## 8. System Operation

1. The HC-SR04 measures the distance to the water surface.
2. The YF-S201 detects water flow through pulse signals.
3. The ESP32 processes the sensor measurements.
4. The ESP32 calculates water level, flow rate, and
   accumulated water volume.
5. The processed readings are transmitted to Firebase
   through a secure internet connection.
6. The web application retrieves the latest sensor readings.
7. The dashboard displays monitoring information.
8. Alerts are displayed when configured conditions are met.

## 9. System Configuration

| Parameter | Configuration |
|---|---|
| Water Level Sensor | HC-SR04 |
| Water Flow Sensor | YF-S201 |
| Ultrasonic TRIG Pin | GPIO 25 |
| Ultrasonic ECHO Pin | GPIO 26 |
| Water Flow Signal Pin | GPIO 27 |
| Sensor Reading Interval | 1 second |
| Firebase Upload Interval | 5 seconds |
| Serial Baud Rate | 115200 |
| Local Web Server Port | 80 |
| Wi-Fi Frequency | 2.4 GHz |
| Network Configuration | WiFiManager |
| Database Node | /sensorData |
| Database Region | asia-southeast1 |

## 10. Repository Structure

    agrimonitor/
    |
    |-- firmware/
    |   |-- AgriMonitor/
    |       |-- AgriMonitor.ino
    |
    |-- hardware/
    |   |-- pin-configuration.md
    |   |-- wiring-guide.md
    |
    |-- database/
    |   |-- database-structure.md
    |   |-- database.rules.json
    |
    |-- setup/
    |   |-- dependencies.md
    |   |-- installation-guide.md
    |   |-- wifi-configuration.md
    |
    |-- index.html
    |-- login.html
    |-- register.html
    |-- profile.html
    |-- settings.html
    |-- firebase.js
    |-- script.js
    |-- profile.js
    |-- settings.js
    |-- style.css
    |-- .gitignore
    |-- README.md

## 11. Installation and Setup

To install and configure the system, refer to the following:

- [Software Dependencies](setup/dependencies.md)
- [Installation Guide](setup/installation-guide.md)
- [Wi-Fi Configuration](setup/wifi-configuration.md)
- [Hardware Pin Configuration](hardware/pin-configuration.md)
- [Hardware Wiring Guide](hardware/wiring-guide.md)
- [Database Structure](database/database-structure.md)
- [Database Security Rules](database/database.rules.json)
- [ESP32 Firmware](firmware/AgriMonitor/AgriMonitor.ino)

## 12. Web Application

The deployed AgriMonitor web application is available at:

[Open AgriMonitor](https://josielderosa-mabini.github.io/agrimonitor/index.html)

Live sensor monitoring depends on the availability of the
ESP32 device, internet connection, Firebase services,
and authorized database access.

## 13. Database Integration

AgriMonitor uses Firebase Realtime Database to store
the latest available sensor readings.

The main sensor data includes:

- Water level percentage
- Water flow rate
- Accumulated water volume
- Ultrasonic distance
- Water flow status
- Last updated timestamp

The ESP32 uploads sensor readings every five seconds
under normal connectivity and authentication conditions.

## 14. Security and Privacy

The system implements the following security measures:

- Firebase Authentication
- Restricted database security rules
- Authorized device account write permissions
- TLS certificate verification
- Password-protected Wi-Fi configuration portal
- Exclusion of private credentials from public source code

Sensitive configuration values are replaced with
placeholders in the public firmware.

Authorized credentials must be configured locally
before deploying the system.

## 15. Scope and Limitations

- The system focuses on irrigation monitoring and alerts.
- The prototype measures water level and water flow.
- Remote monitoring requires an internet connection.
- Sensor accuracy depends on calibration and installation.
- Cloud updates may be affected by network interruptions.
- The sensorData node stores the latest readings rather
  than a permanent historical record.
- Accumulated water volume resets when the ESP32 restarts.
- The prototype does not include a water pump.
- Automatic irrigation control is not implemented.

## 16. Future Improvements

- Integration of automatic water pump control.
- Long-term historical data storage.
- Additional environmental and agricultural sensors.
- Improved weather-resistant hardware enclosure.
- Enhanced alert delivery mechanisms.
- Support for multiple irrigation monitoring devices.
- Alternative power sources for agricultural deployment.

## 17. Project Documentation

A separate Documentation Repository is intended to contain
the project's academic and technical documentation,
including:

- Project documentation
- System architecture diagrams
- Hardware specifications
- Bill of materials
- Technical implementation documentation
- Testing procedures and results
- User and technical manuals
- Deployment records
- Issues and improvement records

## 18. Project Purpose

This project is developed for academic purposes as an
IoT-based technological solution supporting irrigation
monitoring and agricultural water management.

## 19. Acknowledgment

The development of AgriMonitor is part of the academic
requirements of the Bachelor of Science in Computer
Science program at Mabini Colleges, Inc.

---

**AgriMonitor**

Smart Irrigation Monitoring for Small-Scale Farms.
