# AgriMonitor Firebase Database Structure

## 1. Overview

AgriMonitor uses Firebase Realtime Database as its cloud-based
database for storing and retrieving irrigation monitoring data.

The ESP32 collects sensor readings and uploads the latest
measurements to Firebase. The web application uses the
database for remote monitoring.

## 2. Database Configuration

- Platform: Firebase Realtime Database
- Project ID: agrimonitor-iot
- Database Region: asia-southeast1
- Data Format: JSON
- Communication Protocol: HTTPS
- Device Authentication: Firebase Email and Password
- Sensor Upload Interval: 10 seconds

## 3. Database Structure

The main database node used by the current ESP32 firmware
is `/sensorData`.

Example data captured from the Firebase Console:

```json
{
  "sensorData": {
    "distance": 20.87,
    "flowRate": 0,
    "lastUpdated": 1795968876854,
    "status": "NO FLOW",
    "totalWater": 2.086,
    "waterLevel": 7.92
  },
  "waterLevel": 10
}
```

## 4. Data Dictionary

| Field | Data Type | Unit | Description |
|---|---|---|---|
| distance | Number | cm | Distance between the ultrasonic sensor and water surface |
| flowRate | Number | L/min | Current water flow rate |
| lastUpdated | Number | Milliseconds | Firebase server timestamp of the latest upload |
| status | String | N/A | Current water flow status |
| totalWater | Number | L | Accumulated water volume since device startup |
| waterLevel | Number | % | Calculated water level percentage |

Invalid distance and water level readings are represented
as null in the firmware's JSON payload.

## 5. Data Communication

1. The ESP32 collects readings from the HC-SR04 ultrasonic
   sensor and YF-S201 water flow sensor.
2. Sensor readings are processed by the ESP32.
3. The ESP32 connects to the internet using Wi-Fi.
4. Firebase Authentication verifies the device credentials.
5. Sensor readings are uploaded to the `/sensorData` node.
6. The web application retrieves the monitoring data.
7. The dashboard displays the latest sensor readings.

## 6. Data Update Mechanism

The ESP32 reads sensor measurements every second and
uploads the latest available readings to Firebase every
five seconds when connected and authenticated.

The `/sensorData` node is updated with the latest readings.
This node does not maintain a permanent historical record.

## 7. Additional Database Entry

A separate `/waterLevel` entry exists at the database root.

This entry is not updated by the current ESP32 firmware.
Its purpose and application dependencies require further
verification before removal.

## 8. Database Security

- Firebase Authentication is used by the ESP32.
- TLS certificate verification is enabled.
- Database access must be controlled through Firebase
  Realtime Database Security Rules.
- Private credentials must not be included in the repository.
- Actual database access permissions must be verified.

## 9. Related System Files

- `firebase.js`
- `script.js`
- `firmware/AgriMonitor/AgriMonitor.ino`
- `database/database.rules.json`
