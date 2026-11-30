# AgriMonitor Hardware Pin Configuration

## 1. Microcontroller

- Device: ESP32 Development Board
- Operating Logic Voltage: 3.3V
- Communication: Wi-Fi
- Serial Baud Rate: 115200

## 2. GPIO Pin Assignment

| Component | Signal | ESP32 Pin | Direction |
|---|---|---|---|
| YF-S201 Water Flow Sensor | Pulse Signal | GPIO 27 | Input |
| Ultrasonic Sensor | Trigger (TRIG) | GPIO 25 | Output |
| Ultrasonic Sensor | Echo (ECHO) | GPIO 26 | Input |

## 3. Water Flow Sensor Calibration

- Sensor Model: YF-S201
- Calibration Factor: 7.7167
- Pulses per Liter: 463.0
- Flow Rate Unit: Liters per minute (L/min)
- Total Water Volume Unit: Liters (L)

## 4. Water Level Sensor Calibration

- Sensor Type: Ultrasonic Distance Sensor
- Empty Distance: 22.16 cm
- Full Distance: 5.90 cm
- Water Level Range: 0–100%
- Distance Measurement Unit: Centimeters (cm)

## 5. System Configuration

- Sensor Reading Interval: 1 second
- Firebase Upload Interval: 5 seconds
- Local Web Server Port: 80
- Network Configuration: WiFiManager
- Cloud Platform: Firebase Realtime Database

## 6. Hardware Safety

- All connected components must share a common ground.
- ESP32 GPIO pins operate at 3.3V logic.
- Signals exceeding 3.3V require appropriate voltage conversion.
- Verify all connections before supplying power.
- Keep electronic components protected from water.

## 7. Firmware Reference

The pin assignments and calibration values are based on the
AgriMonitor firmware located at:

`firmware/AgriMonitor/AgriMonitor.ino`
