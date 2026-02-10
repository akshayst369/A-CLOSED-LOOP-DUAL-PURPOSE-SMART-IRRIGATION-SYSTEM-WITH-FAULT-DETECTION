#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h> // Download ESP32 Blynk Library or download BlynkSimpleEsp32 from PlatformIO Library Manager

char ssid[] = "Wokwi-GUEST"; // Your WiFi SSID(name)
char pass[] = ""; //Your WiFi password

const int SOIL_SENSOR_PIN = 34;
const int FLAME_SENSOR_PIN = 35;
const int FLOW_SENSOR_PIN = 4;
const int PUMP_RELAY_PIN = 25;
const int VALVE_RELAY_PIN = 26;
const int BUZZER_PIN = 27;

#define V_SOIL_MOISTURE V1
#define V_FLOW_RATE     V2
#define V_SYSTEM_STATUS V3
#define V_PUMP_OVERRIDE V4
#define V_FAULT_RESET   V5

const int SOIL_DRY_THRESHOLD = 2500;
const long FAULT_TIMEOUT = 10000;

BlynkTimer timer;
bool pumpState = LOW;
bool faultState = false;
unsigned long faultCheckStartTime = 0;

float flowRate = 0.0;
const float FLOW_CALIBRATION_FACTOR = 7.5;

void setup() {
  Serial.begin(115200);
  Serial.println("System Booting...");

  pinMode(SOIL_SENSOR_PIN, INPUT);
  pinMode(FLAME_SENSOR_PIN, INPUT);
  pinMode(FLOW_SENSOR_PIN, INPUT); 

  pinMode(PUMP_RELAY_PIN, OUTPUT);
  pinMode(VALVE_RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(PUMP_RELAY_PIN, LOW);
  digitalWrite(VALVE_RELAY_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // --- BLYNK SETUP (WOKWI DNS FIX) ---
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, checkSystemLogic);
  timer.setInterval(1000L, calculateFlowRate);
}

void loop() {
  Blynk.run();
  timer.run();
}

void checkSystemLogic() {
  int soilMoisture = analogRead(SOIL_SENSOR_PIN);
  bool flameDetected = digitalRead(FLAME_SENSOR_PIN);

  Blynk.virtualWrite(V_SOIL_MOISTURE, soilMoisture);

  if (flameDetected) {
    if (!faultState) {
      Serial.println("FIRE DETECTED!");
      Blynk.virtualWrite(V_SYSTEM_STATUS, "FIRE DETECTED!");
      Blynk.logEvent("fire_alert", "CRITICAL: FIRE DETECTED at the farm!");
      controlActuators(HIGH, HIGH, HIGH);
    }
    return;
  }

  if (faultState) {
    Serial.println("System in FAULT state. Awaiting reset.");
    Blynk.virtualWrite(V_SYSTEM_STATUS, "PUMP FAILURE! RESET REQ'D.");
    return;
  }

  if (soilMoisture > SOIL_DRY_THRESHOLD) {
    Serial.println("Soil is dry. Starting irrigation.");
    Blynk.virtualWrite(V_SYSTEM_STATUS, "Irrigating...");
    controlActuators(HIGH, HIGH, LOW);
  } else {
    Serial.println("System OK. Soil is wet.");
    Blynk.virtualWrite(V_SYSTEM_STATUS, "System OK. Monitoring...");
    controlActuators(LOW, LOW, LOW);
  }

  checkPumpFault();
}

void controlActuators(bool pump, bool valve, bool buzzer) {
  pumpState = pump;
  digitalWrite(PUMP_RELAY_PIN, pumpState);
  digitalWrite(VALVE_RELAY_PIN, valve);
  digitalWrite(BUZZER_PIN, buzzer);

  if (pumpState == HIGH) {
    if (faultCheckStartTime == 0) {
      faultCheckStartTime = millis();
      Serial.println("Pump ON. Starting fault check timer.");
    }
  } else {
    faultCheckStartTime = 0;
  }
}

void calculateFlowRate() {
  bool flowSwitchState = digitalRead(FLOW_SENSOR_PIN);

  // --- SMARTER SIMULATION LOGIC ---
  // Only show flow if the PUMP is ON and the SWITCH is ON
  if (pumpState == HIGH && flowSwitchState == HIGH) {
    flowRate = 8.0; // Pretend flow is 8.0 L/min
  } else {
    // Otherwise, there is no flow
    flowRate = 0.0;
  }
  // --- END OF NEW LOGIC ---

  Serial.print("Flow Rate (Simulated): ");
  Serial.print(flowRate);
  Serial.println(" L/min");
  
  Blynk.virtualWrite(V_FLOW_RATE, flowRate);
}

void checkPumpFault() {
  if (pumpState == HIGH && !faultState) {
    if (millis() - faultCheckStartTime > FAULT_TIMEOUT) {
      if (flowRate < 0.5) {
        Serial.println("!!! PUMP FAILURE DETECTED !!!");
        Blynk.virtualWrite(V_SYSTEM_STATUS, "PUMP FAILURE!");
        Blynk.logEvent("pump_fault", "CRITICAL: PUMP FAILURE DETECTED! (No Flow)");
        faultState = true;
        controlActuators(LOW, LOW, HIGH);
      } else {
        faultCheckStartTime = millis();
        Serial.println("Flow detected. Fault timer reset.");
      }
    }
  }
}

BLYNK_WRITE(V_PUMP_OVERRIDE) {
  int value = param.asInt();
  if (value == 1 && !faultState) {
    controlActuators(HIGH, HIGH, LOW);
  }
}

BLYNK_WRITE(V_FAULT_RESET) {
  int value = param.asInt();
  if (value == 1) {
    Serial.println("--- FAULT RESET RECEIVED ---");
    faultState = false;
    faultCheckStartTime = 0;
    controlActuators(LOW, LOW, LOW);
    Blynk.virtualWrite(V_SYSTEM_STATUS, "Fault Reset. Monitoring...");
  }
}
