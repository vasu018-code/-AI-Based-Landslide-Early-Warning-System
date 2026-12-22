# 🌍 AI-Based Landslide Early Warning System Using ESP32

## 📌 Project Overview

An IoT-based landslide early warning prototype developed for Fusion Hackathon at KPR Institute of Engineering and Technology.

This project uses an ESP32 microcontroller integrated with soil moisture, rainfall and ground tilt sensors to monitor environmental conditions and identify potential landslide warning situations.

## 🎯 Project Objectives

- Monitor soil moisture levels.
- Detect rainfall conditions.
- Measure ground tilt variations.
- Identify potential landslide risk conditions.
- Generate visual and audio warning alerts.
- Develop a low-cost landslide monitoring prototype.

## 🔧 Hardware Components

1. ESP32 DevKit
2. Soil Moisture Sensor
3. Rain Sensor
4. MPU6050 Tilt Sensor
5. SSD1306 OLED Display
6. Buzzer
7. LED
8. Connecting Wires and Breadboard

## 📍 Pin Configuration

| Component | ESP32 Pin |
|---|---|
| Soil Moisture Sensor | GPIO 34 |
| Rain Sensor | GPIO 35 |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| OLED SDA | GPIO 18 |
| OLED SCL | GPIO 19 |
| Buzzer | GPIO 25 |
| LED | GPIO 26 |

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- Adafruit SSD1306 Library
- Adafruit GFX Library
- Adafruit MPU6050 Library
- Adafruit Unified Sensor Library

## ⚙️ Working Principle

The ESP32 collects data from three important sensors:

1. Soil Moisture Sensor – Monitors soil moisture.
2. Rain Sensor – Detects rainfall conditions.
3. MPU6050 – Measures ground tilt variations.

The program evaluates sensor readings using predefined threshold conditions.

The system identifies three monitoring levels:

- SAFE – Normal monitoring condition.
- WATCH – Increased monitoring condition.
- LANDSLIDE WARNING – Warning conditions detected.

When warning conditions are detected, the OLED displays a warning message and the buzzer and LED are activated.

## 🚨 Alert System

- SAFE: No alert.
- WATCH: LED indicator ON.
- LANDSLIDE WARNING: Buzzer and LED activated.

## 🔬 Sensor Calibration

The following calibration values are used:

- SOIL_DRY = 3200
- SOIL_WET = 1400
- RAIN_DRY = 4095
- RAIN_WET = 1500

These values should be adjusted according to actual sensor readings.

## 🚀 Future Enhancements

- Machine Learning-based risk prediction.
- Wi-Fi-based remote monitoring.
- SMS emergency notifications.
- Solar-powered operation.
- Cloud-based monitoring dashboard.
- Improved prediction using real-world environmental data.

## 🏆 Hackathon Details

Event: Fusion Hackathon

Institution: KPR Institute of Engineering and Technology (KPRIET)

Project Domain: Internet of Things (IoT), Embedded Systems and Disaster Management.

## 👥 Team Members

This project was collaboratively developed by:

1. Vasantha Priya S
2. Deepika S
3. Subanishree S
4. Harini S
5. Shravani R

## ⚠️ Disclaimer

This project is an experimental educational prototype. It is not a certified landslide prediction system and should not replace official disaster warnings or professional monitoring systems.

## 📂 Repository Files

- README.md – Project documentation.
- landslide_warning.ino – ESP32 Arduino source code.
-
