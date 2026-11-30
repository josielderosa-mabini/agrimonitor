# AgriMonitor Hardware Wiring Guide

## 1. Overview

This guide describes the hardware components, sensor connections,
power requirements, and safety precautions of the AgriMonitor
IoT-based irrigation monitoring system.

## 2. Hardware Components

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- YF-S201 Water Flow Sensor
- 4-Channel HV/LV Logic Level Converter
- Breadboards
- Jumper Wires
- Charger / Power Adapter
- Water Container
- Water Hose

## 3. ESP32 Power Supply

## 3. ESP32 Power Supply

During the initial development and testing phase, the ESP32
was powered through a USB cable connected to a laptop.
This setup was used for programming, uploading firmware,
sensor calibration, and serial monitoring.

In the final prototype, the ESP32 is powered using a charger
or power adapter, allowing the system to operate independently
without requiring a continuous connection to a laptop.

The power supply must provide a stable voltage suitable for
the ESP32 development board and connected components.

| Sensor Pin | Required Connection |
|---|---|
| VCC | 5V Supply |
| GND | Common Ground |
| TRIG | ESP32 GPIO 25 |
| ECHO | ESP32 GPIO 26 through voltage conversion |

The ECHO signal must be reduced to a safe 3.3V logic level
before entering the ESP32 GPIO pin.

The sensor must be positioned above the water surface.

## 5. YF-S201 Water Flow Sensor

The YF-S201 measures the flow rate and total volume of water
passing through the irrigation hose.

| Wire Color | Function | Required Connection |
|---|---|---|
| Red | Power | 5V Supply |
| Black | Ground | Common Ground |
| Yellow | Pulse Signal | ESP32 GPIO 27 through logic level converter |

The flow sensor must be installed according to the water
flow direction indicated on its housing.

## 6. Logic Level Converter

The 4-channel HV/LV logic level converter provides voltage
compatibility between the sensors and the ESP32.

| Converter Pin | Required Connection |
|---|---|
| HV | 5V Supply |
| LV | ESP32 3.3V |
| GND | Common Ground |

The high-voltage sensor signals must be connected to the
appropriate HV channels, with their corresponding LV channels
connected to the ESP32 input pins.

## 7. Hardware Safety Precautions

- Disconnect the power supply before modifying the wiring.
- Ensure that all components share a common ground.
- Do not connect 5V signals directly to ESP32 GPIO pins.
- Check voltage levels using a multimeter.
- Keep the ESP32, breadboards, and electronic connections dry.
- Protect the HC-SR04 sensor from direct water exposure.
- Secure all jumper wires and hose connections.
- Check for water leaks before operating the prototype.

## 8. System Limitations

The current prototype focuses on water level and water flow
monitoring.

No water pump or automatic irrigation control mechanism is
included in the current implementation.

## 9. Firmware Reference

For GPIO assignments and sensor calibration values, refer to:

- `firmware/AgriMonitor/AgriMonitor.ino`
- `hardware/pin-configuration.md`
