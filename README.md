# A Closed-Loop Dual-Purpose Smart Irrigation System with Fault Detection

## Overview  
This project implements an **IoT-based closed-loop irrigation and fire alert system** using ESP32 and Blynk Cloud.  
It performs two critical functions for farmlands:

1. **Closed-loop smart irrigation** based on soil moisture feedback.  
2. **Fire detection and alert system** using an IR flame sensor.

The system also includes **pump fault detection** using a flow sensor to ensure safe and reliable operation.

---

## Key Features

- Closed-loop irrigation using soil moisture feedback  
- Automatic pump and solenoid valve control  
- Pump failure detection using YFS201 flow sensor  
- IR flame-based fire detection and alert  
- Blynk cloud integration with:
  - Real-time monitoring  
  - Email alerts  
  - Manual pump override  
  - Fault reset  
- Visual indicators:
  - Pump status LED  
  - Valve status LED  
  - Fire alert LED + buzzer  

---

## System Logic (High Level)

### Irrigation Mode
- Soil moisture is read continuously (0–4096).
- If moisture > **2500 (dry)**:
  - Pump turns ON.
  - Valve opens.
  - Flow sensor is monitored for 10 seconds.
- If no flow is detected within 10 seconds:
  - System enters **FAULT STATE**.
  - Pump shuts down.
  - Manual reset required from Blynk.

### Fire Mode
- If flame is detected:
  - Pump turns ON.
  - Valve opens.
  - Buzzer activates.
  - Blynk sends **critical alert email**.
- This does not extinguish fire but **delays fire spread**.

---

## Hardware Used

- ESP32  
- Soil Moisture Sensor (or Potentiometer for simulation)  
- IR Flame Sensor  
- YFS201 Flow Sensor  
- Relay Module (Pump + Valve)  
- Buzzer  
- LEDs (3)

---

## Software & Platforms

- Arduino IDE / PlatformIO  
- Blynk Cloud  
- Wokwi Simulator  

---

## How to Run (Arduino IDE / Real ESP32)

1. Install required libraries using **Arduino Library Manager**:
   - `Blynk`
   - `WiFi`

2. Create a **Blynk Template**.

3. Copy:
   - Template ID  
   - Template Name  
   - Auth Token  

4. Replace in code:
```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

char ssid[] = "YOUR_WIFI";
char pass[] = "YOUR_PASSWORD";
```

5. Upload the .ino file to ESP32.

---

## How to Run (Wokwi Simulation)

1. Open project in Wokwi.

2. Copy the contents of diagram.json from this repository.

3. Open Wokwi’s diagram.json as a text file and paste the configuration.

4. Paste the .ino code.

5. Use these credentials:
```cpp
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
```

6. Start simulation.

---

## How to Run (PlatformIO)

1. Open the project in VS Code.

2. Install required libraries via:
  - PlatformIO Home → Libraries
  - Search and install `Blynk` and `WiFi`

3. Update `platformio.ini` with your board configuration.

4. Replace credentials in code:
```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

char ssid[] = "YOUR_WIFI";
char pass[] = "YOUR_PASSWORD";
```

5. Click **PlatformIO: Build** to compile.

6. Click **PlatformIO: Upload** to deploy to ESP32.

---

## Blynk Dashboard Setup

Use either mobile app or web dashboard.

### Required Widgets

#### 2 Gauges
- **V1** → Soil Moisture
- **V2** → Flow Rate

#### 1 LCD Display
- **V3** → System Status

#### 2 Buttons
- **V4** → Manual Pump Start
- **V5** → Fault Reset

### Virtual Pins Mapping

| Function | Virtual Pin |
|----------|------------|
| Soil Moisture | V1 |
| Flow Rate | V2 |
| System Status | V3 |
| Manual Pump | V4 |
| Fault Reset | V5 |

---

## Closed Loop Nature

This system implements a true feedback control loop:

- **Output** (water flow) directly affects next input (soil moisture).
- The system continuously **self-corrects without human intervention**.

---

## Academic Relevance

This project demonstrates:

- Embedded Systems
- IoT Cloud Integration
- Control Systems (Closed Loop)
- Fault Tolerant Design
- Real-time Monitoring and Automation

**Suitable for:**

- Final year projects
- Research demonstrations
- Smart agriculture portfolios

---

## Author Note

This repository contains a **fully implemented and tested system**.

It is not a prototype — it represents a **complete functional deployment model** for smart agriculture.

