Machine Health Monitoring System

📌 Overview

The Machine Health Monitoring System is an Arduino-based IoT project designed to monitor important machine operating parameters and identify abnormal conditions.

The system monitors temperature, vibration, current, and voltage. The voltage and current values are used to calculate the machine's power consumption using:

Power = Voltage × Current

Based on power consumption, temperature, and vibration levels, the system classifies the machine condition into three states:

- 🟢 EFFICIENT – Normal operating condition
- 🟡 RECHECK – Moderate abnormality detected; inspection recommended
- 🔴 CRITICAL – Severe condition detected; immediate attention required

A buzzer is activated only when the machine reaches the CRITICAL state.

---

⚙️ Components Used

- Arduino Uno
- TMP36 Temperature Sensor
- Force Sensitive Resistor (FSR)
- 2 × Potentiometers
- Green LED
- Yellow LED
- Red LED
- Buzzer
- Resistors
- Breadboard
- Jumper wires

---

🔌 Sensor Configuration

Parameter| Component| Arduino Pin
Temperature| TMP36| A0
Vibration| FSR| A1
Current| Potentiometer 1| A2
Voltage| Potentiometer 2| A3

Output Configuration

Output| Arduino Pin| Function
Green LED| 8| Efficient
Yellow LED| 9| Recheck
Red LED| 10| Critical
Buzzer| 11| Critical alarm

---

🔄 Working Principle

The system continuously reads data from all connected sensors.

1. Temperature Monitoring

The TMP36 sensor provides an analog voltage corresponding to temperature.

The Arduino converts the ADC reading into voltage and then calculates temperature in Celsius.

The temperature thresholds are:

- Below 50°C → Normal
- 50°C to 64.99°C → Warning
- 65°C or above → Critical

2. Vibration Monitoring

The FSR is used to simulate vibration levels.

The analog reading ranges from 0 to 1023.

- Below 400 → Normal
- 400 to 699 → Warning
- 700 or above → Critical

3. Current and Voltage Monitoring

Two potentiometers are used in the Tinkercad simulation to simulate machine current and voltage.

The simulated ranges are:

- Current: 0–30 A
- Voltage: 0–250 V

4. Power Calculation

The Arduino calculates power using:

P = V × I

where:

- P = Power in Watts
- V = Voltage in Volts
- I = Current in Amperes

Power thresholds:

- Below 3000 W → Efficient
- 3000–5999.99 W → Recheck
- 6000 W or above → Critical

---

🧠 Machine Health Decision Logic

Power consumption is used as the primary indicator of machine condition.

Temperature and vibration act as additional safety parameters.

An important feature of the system is that temperature and vibration can only worsen the machine status, never improve it.

For example, even if power consumption is normal, excessive temperature or vibration can change the machine status to RECHECK or CRITICAL.

┌─────────────────── INPUT PARAMETERS ───────────────────┐
│                                                        │
│  Temperature    Vibration    Current    Voltage       │
│      │             │            │          │           │
└──────┼─────────────┼────────────┼──────────┼───────────┘
       │             │            │          │
       └─────────────┴────────────┴──────────┘
                         │
                         ▼
                  ┌─────────────┐
                  │ Arduino Uno │
                  └──────┬──────┘
                         │
                         ▼
                  ┌─────────────┐
                  │   Calculate │
                  │ Power = V×I │
                  └──────┬──────┘
                         │
                         ▼
                  ┌─────────────┐
                  │Health Status│
                  │   Analysis  │
                  └──────┬──────┘
                         │
              ┌──────────┼──────────┐
              ▼          ▼          ▼
          EFFICIENT    RECHECK    CRITICAL
              │          │          │
              ▼          ▼          ├── Red LED ON
         Green LED    Yellow LED    └── Buzzer ON
            ON           ON
---

🚦 Output Indications

🟢 EFFICIENT

The machine is operating within normal limits.

- Green LED → ON
- Yellow LED → OFF
- Red LED → OFF
- Buzzer → OFF

🟡 RECHECK

A moderate abnormality has been detected.

- Green LED → OFF
- Yellow LED → ON
- Red LED → OFF
- Buzzer → OFF

The machine should be inspected.

🔴 CRITICAL

A severe condition has been detected.

- Green LED → OFF
- Yellow LED → OFF
- Red LED → ON
- Buzzer → ON

Immediate inspection or maintenance is recommended.

---

🛠️ Software

- Arduino IDE
- Arduino C/C++
- Autodesk Tinkercad Circuits

The complete Arduino source code is available in:

"machine_health_monitoring.ino"

---

🧪 Simulation

The complete circuit is simulated
