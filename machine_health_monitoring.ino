/* =========================================================
   MACHINE HEALTH MONITORING SYSTEM - Tinkercad Simulation
   ---------------------------------------------------------
   Sensors:
     - TMP sensor        -> TEMPERATURE reading         (A0)
     - Force Sensor (FSR) -> VIBRATION reading           (A1)
     - Potentiometer 1   -> simulates CURRENT reading    (A2)
     - Potentiometer 2   -> simulates VOLTAGE reading    (A3)

   Outputs:
     - Green LED  -> EFFICIENT working, low power draw   (pin 10)
     - Yellow LED -> RECHECK, moderate power draw        (pin 9)
     - Red LED    -> CRITICAL, near-maximum power draw   (pin 8)
     - Buzzer     -> sounds ONLY when CRITICAL           (pin 11)

   Machine condition is decided mainly by POWER = VOLTAGE x CURRENT.
   Temperature and vibration are also monitored and can push the
   status to a worse state (they can never make it better) - so an
   overheating or excessively vibrating machine still gets flagged
   even if its power draw looks normal.
   ========================================================= */

// ---------- PIN DEFINITIONS ----------
#define PIN_TEMP_SENSOR   A0
#define PIN_FORCE_SENSOR  A1
#define PIN_CURRENT_POT   A2
#define PIN_VOLTAGE_POT   A3

#define PIN_LED_GREEN     8   // EFFICIENT
#define PIN_LED_YELLOW    9    // RECHECK
#define PIN_LED_RED       10    // CRITICAL
#define PIN_BUZZER        11   // sounds only on CRITICAL

// ---------- POWER THRESHOLDS (Watts) ----------
// Power = Voltage x Current. With V up to 250 and I up to 30,
// the maximum possible power is 7500W (both pots turned fully up).
const float POWER_WARN = 3000.0;   // above this -> YELLOW (Recheck)
const float POWER_CRIT = 6000.0;   // above this -> RED (Critical / near-max power)

// ---------- TEMPERATURE THRESHOLDS (Celsius) ----------
const float TEMP_WARN = 50.0;
const float TEMP_CRIT = 65.0;

// ---------- VIBRATION THRESHOLDS (raw FSR 0-1023) ----------
const int VIBRATION_WARN = 400;
const int VIBRATION_CRIT = 700;

void setup() {
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  Serial.begin(9600);
  Serial.println("Machine Health Monitoring System Started...");
}

void loop() {
  // ---------- READ SENSORS ----------
  int rawTemp    = analogRead(PIN_TEMP_SENSOR);
  int rawForce   = analogRead(PIN_FORCE_SENSOR);
  int rawCurrent = analogRead(PIN_CURRENT_POT);
  int rawVoltage = analogRead(PIN_VOLTAGE_POT);

  // ---------- CONVERT TO REAL-WORLD UNITS ----------

  // --- TEMPERATURE ---
  // TMP36-style sensor: output = 10mV per degree C, with a 500mV offset at 0C.
  // Step 1: convert the raw 0-1023 ADC reading to a voltage (0-5V).
  float tempVoltage = rawTemp * (5.0 / 1023.0);
  // Step 2: subtract the 0.5V offset, then divide by 10mV/C to get degrees C.
  float temperature = (tempVoltage - 0.5) * 100.0;

  // --- CURRENT & VOLTAGE (from potentiometers) ---
  float current = map(rawCurrent, 0, 1023, 0, 300) / 10.0;   // 0.0 - 30.0 A
  float voltage = map(rawVoltage, 0, 1023, 0, 2500) / 10.0;  // 0.0 - 250.0 V

  // --- POWER ---
  float power = voltage * current; // Watts (P = V x I)

  // --- VIBRATION ---
  int vibration = rawForce; // raw FSR value, 0-1023

  // ---------- DETERMINE MACHINE CONDITION ----------
  // 0 = EFFICIENT (green), 1 = RECHECK (yellow), 2 = CRITICAL (red + buzzer)
  int status = 0;

  // Power is the main health indicator: how much of the machine's
  // maximum power capacity is currently being drawn.
  if (power >= POWER_CRIT) {
    status = 2; // near-maximum power draw -> CRITICAL
  } else if (power >= POWER_WARN) {
    status = 1; // moderate power draw -> RECHECK
  } else {
    status = 0; // low power draw -> EFFICIENT
  }

  // Temperature can only escalate the status, never reduce it
  if (temperature >= TEMP_CRIT) {
    status = 2;
  } else if (temperature >= TEMP_WARN && status < 1) {
    status = 1;
  }

  // Vibration can only escalate the status, never reduce it
  if (vibration >= VIBRATION_CRIT) {
    status = 2;
  } else if (vibration >= VIBRATION_WARN && status < 1) {
    status = 1;
  }

  // ---------- DRIVE LEDs (exactly one ON at a time) ----------
  digitalWrite(PIN_LED_GREEN,  status == 0 ? HIGH : LOW);
  digitalWrite(PIN_LED_YELLOW, status == 1 ? HIGH : LOW);
  digitalWrite(PIN_LED_RED,    status == 2 ? HIGH : LOW);

  // ---------- BUZZER: only for CRITICAL ----------
  if (status == 2) {
    tone(PIN_BUZZER, 1000); // alert tone
  } else {
    noTone(PIN_BUZZER);
  }

  // ---------- SERIAL DEBUG OUTPUT ----------
  Serial.print("Temp: ");     Serial.print(temperature); Serial.print(" C | ");
  Serial.print("Vibration: ");Serial.print(vibration);   Serial.print(" | ");
  Serial.print("Current: ");  Serial.print(current);     Serial.print(" A | ");
  Serial.print("Voltage: ");  Serial.print(voltage);     Serial.print(" V | ");
  Serial.print("Power: ");    Serial.print(power);       Serial.print(" W | ");

  Serial.print("Status: ");
  if (status == 0) Serial.println("EFFICIENT");
  else if (status == 1) Serial.println("RECHECK");
  else Serial.println("CRITICAL - ALARM ON");

  delay(500); // update twice a second
}
