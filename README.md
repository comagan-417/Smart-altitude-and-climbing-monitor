# 🏔️ Smart Altitude And Climbing Monitor 

## 📌 Project Overview

The **Smart Altitude and Climbing Monitor** is an ESP32-based embedded system designed to monitor environmental conditions and movement parameters during climbing activities.

The system integrates multiple sensors to measure temperature, atmospheric pressure, altitude, acceleration, and angular velocity. It also displays real-time readings along with date and time information on an OLED display.

An LED-based alert mechanism indicates potentially unsafe environmental conditions based on predefined pressure and altitude thresholds.

## 🎯 Objectives

- Monitor environmental conditions during climbing.
- Measure temperature, atmospheric pressure, and altitude.
- Track acceleration and angular velocity using an MPU6050 sensor.
- Display real-time sensor readings on an OLED display.
- Maintain accurate time using an RTC module.
- Provide visual alerts through red and green LEDs.

## 🛠️ Components Used

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| BMP180 (BMP085 compatible) | Temperature, pressure, and altitude measurement |
| MPU6050 | Acceleration and gyroscope measurement |
| DS1307 RTC | Real-time clock |
| 0.96-inch OLED Display | Sensor data visualization |
| Red LED | Warning indication |
| Green LED | Normal condition indication |
| Breadboard & Jumper Wires | Circuit connections |

## 🔌 Pin Configuration

### I2C Communication

| Device | SDA | SCL |
|---|---|---|
| BMP180 | GPIO 21 | GPIO 22 |
| MPU6050 | GPIO 21 | GPIO 22 |
| OLED | GPIO 21 | GPIO 22 |
| DS1307 RTC | GPIO 25 | GPIO 26 |

The project uses two separate I2C buses to communicate with the sensors and RTC module.

### LED Connections

| LED | ESP32 GPIO |
|---|---|
| Red LED | GPIO 2 |
| Green LED | GPIO 4 |

## ⚙️ Working Principle

1. The ESP32 initializes the BMP180, MPU6050, DS1307 RTC, and OLED display.
2. The BMP180 measures temperature and atmospheric pressure.
3. Altitude is calculated using atmospheric pressure readings.
4. The MPU6050 measures acceleration along the X, Y, and Z axes and angular velocity along three axes.
5. The DS1307 RTC provides real-time clock information.
6. All sensor readings are displayed continuously on the OLED.
7. The LED indication changes according to the programmed pressure and altitude thresholds.

## 🚨 Alert Conditions

The system uses the following conditions:

**Warning Condition:**
- Atmospheric pressure below 95000 Pa.
- OR altitude above 1000 metres.

**Normal Condition:**
- Atmospheric pressure is at least 95000 Pa.
- AND altitude is at most 1000 metres.

| Condition | Red LED | Green LED |
|---|---|---|
| Warning | ON | OFF |
| Normal | OFF | ON |

## 🖥️ OLED Display Output

The OLED displays the following information:

- Project title: SMART CLIMB MONITOR
- Temperature (°C)
- Atmospheric pressure (hPa)
- Altitude (m)
- Acceleration (X, Y, Z)
- Angular velocity (X, Y, Z)
- Real-time clock (HH:MM:SS)

## 📚 Libraries Required

Install the following libraries through the Arduino IDE Library Manager:

- Adafruit BMP085 Library
- Adafruit MPU6050
- RTClib
- Adafruit GFX Library
- Adafruit SSD1306
- Wire Library (included with ESP32 Arduino core)

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- USB cable for programming
- Required sensor libraries

## 🔄 Communication Protocol

The project uses **I2C (Inter-Integrated Circuit)** communication.

Two I2C interfaces are configured:

- Default I2C bus (`Wire`) for BMP180, MPU6050, and OLED.
- Secondary I2C bus (`rtcWire`) for DS1307 RTC.

This arrangement allows the RTC to operate on a separate I2C bus.

## 🌟 Key Features

- Multi-sensor integration.
- Real-time environmental monitoring.
- Altitude estimation.
- Motion and orientation-related measurements.
- Dual I2C communication.
- OLED-based monitoring interface.
- Threshold-based LED warning system.
- Independent RTC module.

## 🚀 Future Improvements

- Add GPS for location tracking.
- Implement a buzzer for emergency alerts.
- Add wireless monitoring using Wi-Fi or Bluetooth.
- Implement fall detection using MPU6050 data.
- Add data logging for historical analysis.
- Develop a mobile dashboard for real-time monitoring.

## 👨‍💻 Project Category

**Embedded Systems | IoT | Sensor Interfacing | ESP32 | I2C Communication**

---

*Developed using ESP32 and multiple sensor modules for real-time environmental and motion monitoring.*
