# Smart Home Controller – Embedded Systems

An Arduino/ESP32-based smart home automation controller: motion- and
light-based automatic lighting, temperature-based fan control with
hysteresis, a motion-triggered security alarm, and manual override —
all with a live LCD status display. Fully demonstrable with or
without physical hardware.

## Overview
The controller continuously reads a PIR motion sensor, an LDR
(ambient light), and a DHT11/DHT22 temperature sensor, along with
manual and security-mode switches. It applies a fixed priority order
— **security > manual override > automatic rules** — to decide the
state of a simulated light, fan, buzzer, and status LEDs, and reports
everything on a 16x2 LCD and the Serial Monitor.

## Problem Statement
Manually operating lights, fans, and security systems wastes energy
and is easy to forget (lights left on, fans left running, no
automated intrusion response). An embedded controller that senses
real conditions and reacts automatically — while still respecting
manual control — solves this at low cost.

## Objectives
- Interface PIR, LDR, and DHT sensors with a microcontroller
- Implement automatic lighting (motion + darkness, with timeout)
- Implement temperature-based fan control with hysteresis
- Implement a motion-triggered, latched security alarm
- Support manual override with a clear priority order
- Display live status on an LCD
- Provide a full virtual-simulation path for students without hardware

## Industry Relevance
The sense → decide → actuate → report pipeline built here underlies:
- Smart homes and smart buildings/offices
- Hotels (occupancy-based climate/lighting control)
- Hospitals and shopping malls (building management systems)
- Industrial automation and energy management systems
- Security and intrusion-detection systems

**Business value:** energy savings, convenience, safety, centralized
control, reduced electricity wastage, security monitoring, improved
user experience.

**Relevant roles:** Embedded Systems Engineer, Firmware Engineer, IoT
Engineer, Electronics Engineer, Automation Engineer, Hardware-Software
Integration Engineer.

## Features
- Real-time PIR, LDR, and DHT sensor sampling
- Motion + darkness-based automatic lighting with no-motion timeout
- Temperature-based fan control with hysteresis (no rapid switching)
- Armed/disarmed security mode with latched intruder alarm
- Manual override switches with defined priority over automation
- Live 16x2 I2C LCD status display + Serial Monitor logging
- Modular code — every subsystem is also a standalone sketch
- No-hardware virtual simulation (Wokwi + Python)

## Hardware Components (Option B — Recommended)

| Component | Purpose |
|-----------|---------|
| Arduino UNO / ESP32 | Central controller |
| PIR motion sensor | Detects human presence |
| LDR + resistor | Measures ambient light |
| DHT11 / DHT22 | Measures temperature |
| LEDs (light, fan) | Safe, low-voltage simulated appliances |
| Buzzer | Security alarm |
| Red / Green LEDs | Alert / status indicators |
| Manual switches (x3) | Light, fan, and security-mode control |
| 16x2 I2C LCD | Status display |
| Breadboard + jumper wires | Prototyping |

Full wiring/pin details: `circuit_diagram/circuit_diagram.md`.

> ⚠️ Student/simulation builds use low-voltage LEDs instead of mains
> appliances. Do not wire this directly to mains AC without proper
> relay isolation and supervision.

## Technologies Used
Embedded C / Arduino, Arduino IDE, `LiquidCrystal I2C` library,
`DHT sensor library` (Adafruit), Wokwi (browser simulation), Python 3
(standalone logic simulator), Git/GitHub.

## Embedded Systems Concepts
Microcontroller I/O, GPIO, digital input/output, analog input (ADC),
sensor interfacing (PIR/LDR/DHT), threshold logic, hysteresis,
conditional/state-based control, `millis()`-based non-blocking
timing, I2C communication (LCD), serial communication for debugging,
priority-based decision architecture, manual override design.

## System Architecture

```
PIR Sensor ───────────┐
LDR ──────────────────┤
Temperature Sensor ───┤
Manual Switches ──────┤
Security Mode Switch ─┤
                       ↓
               Arduino / ESP32
                       ↓
               Control Algorithm
                ↓      ↓      ↓
              Light   Fan   Security
                ↓      ↓      ↓
              LED/    LED/   Buzzer +
              Relay   Relay  Red/Green LED
                       ↓
                  LCD / OLED (status)
```

### Priority / Control Logic

| Priority | Logic | Behavior |
|----------|-------|-----------|
| 1 (highest) | Security | Armed + motion -> alarm; suppresses manual & automatic control while alerting |
| 2 | Manual override | Active switch forces that appliance ON, bypassing automatic rules |
| 3 (lowest) | Automatic rules | Light: motion+dark -> ON, timeout -> OFF. Fan: temperature hysteresis |

Full sensor/threshold/wiring tables: `circuit_diagram/circuit_diagram.md`.

## Circuit Diagram
See `circuit_diagram/circuit_diagram.md` for the complete pin mapping,
wiring table, and component purpose summary.

## Pin Configuration

| Component | Pin |
|-----------|-----|
| PIR OUT | Digital 2 |
| LDR | Analog A0 |
| DHT DATA | Digital 4 |
| Light (simulated) | Digital 5 |
| Fan (simulated) | Digital 6 |
| Buzzer | Digital 7 |
| Red LED | Digital 8 |
| Green LED | Digital 9 |
| Manual light switch | Digital 10 |
| Manual fan switch | Digital 11 |
| Security switch | Digital 12 |
| LCD | SDA/SCL (A4/A5) |

## Automation Logic

**Rule 1 — Automatic Light:** motion detected AND room dark -> light
ON. No motion for `LIGHT_TIMEOUT_MS` (8s default) -> light OFF.

**Rule 2 — Automatic Fan:** temperature > 30°C -> fan ON; temperature
< 28°C -> fan OFF; between the two, fan holds its current state
(hysteresis prevents rapid switching).

**Rule 3 — Security System:** security mode ON AND motion detected ->
buzzer ON, red LED ON, LCD shows "INTRUDER ALERT". The alert is
latched until security mode is turned off.

## Manual Override Logic
If a manual switch is active, it forces that appliance ON directly,
bypassing the automatic rule for that appliance — but only when no
security alert is active (security always takes precedence).

## Security Logic
Security mode is armed/disarmed via a dedicated switch. While armed,
any motion event immediately triggers a latched alarm (buzzer + red
LED + LCD message) that persists until the switch is disarmed —
ensuring a brief motion event isn't missed.

## Folder Structure

```
Smart-Home-Controller-Embedded-System/
├── src/                    # (reserved for future non-Arduino code, e.g. dashboard)
├── arduino_code/           # Complete integrated sketch + standalone modules (01-06)
├── simulation/             # Wokwi guide + Python no-hardware simulator
├── circuit_diagram/        # Wiring instructions and diagrams
├── test_cases/             # (reserved for exported test case files)
├── outputs/                # Saved Serial Monitor logs
├── screenshots/            # Proof-of-work images (see docs/SCREENSHOTS_CHECKLIST.md)
├── reports/                # Test results log
├── docs/                   # Testing, GitHub, proof-plan, report, interview-prep docs
├── README.md
└── .gitignore
```

## Installation
1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Install libraries via Library Manager: `LiquidCrystal I2C` (Frank
   de Brabander), `DHT sensor library` (Adafruit) + `Adafruit Unified
   Sensor`.
3. Wire components per `circuit_diagram/circuit_diagram.md`.

## How to Run

### Real Hardware
1. Connect Arduino/ESP32 via USB.
2. Select board (Tools > Board) and COM port (Tools > Port).
3. Open `arduino_code/smart_home_controller/smart_home_controller.ino`.
4. Compile and upload.
5. Open Serial Monitor (9600 baud).
6. Test individual sensors, then verify full automation.

### Virtual Simulation
See `simulation/SIMULATION_GUIDE.md` for full Wokwi steps, or run
`python3 simulation/python_smart_home_simulator.py` for a
hardware-free, simulator-free logic demonstration.

## Virtual Simulation
Wokwi is used to simulate the full circuit (PIR, LDR, DHT22, LCD,
LEDs, buzzer, switches) with no physical components required. See
`simulation/SIMULATION_GUIDE.md` for exact steps and
`simulation/python_smart_home_simulator.py` as a pure-logic fallback.

## Test Scenarios

| # | Scenario | Expected Output |
|---|----------|--------------------|
| 1 | Bright room + no motion | Light OFF, fan per temperature, security SAFE |
| 2 | Dark room + motion | Light ON |
| 3 | High temperature | Fan ON |
| 4 | Normal temperature | Fan OFF |
| 5 | Security mode ON + motion | Buzzer ON, red LED ON, LCD "INTRUDER ALERT" |
| 6 | Manual override ON | Light/fan forced ON regardless of automatic logic |

Full 15-case test matrix: `docs/TESTING_STRATEGY.md`.

## Sample Output

Serial Monitor:
```
Temperature: 29.5 C
Room: DARK
Motion: DETECTED
Light: ON
Fan: OFF
Security: SAFE
-----------------------------
```

LCD:
```
T:29.5C L:ON
Fan:OFF Sec:OFF
```

## Screenshots
See `docs/SCREENSHOTS_CHECKLIST.md` for exactly what to capture and
suggested filenames. Link them here once collected, e.g.:

```
![Wokwi Circuit](screenshots/02_wokwi_circuit.png)
```

## Results
All 6 demonstration scenarios were verified via the Python logic
simulator (deterministic, reproducible) and are designed to be
reproduced identically in Wokwi or on real hardware. Record your own
run results in `reports/test_results.md`.

## Limitations
- Uses simulated/low-voltage LEDs, not real mains appliances
- Fixed (not adaptive/learned) thresholds
- No persistent data logging or remote connectivity in this build
- DHT11 has lower accuracy/resolution than DHT22 or industrial sensors

## Future Improvements
- Add Wi-Fi/BLE (ESP32) for a mobile/web dashboard and remote alerts
- Real relay integration for mains appliances (with proper isolation)
- Data logging and energy-usage tracking
- Runtime-adjustable thresholds via UI instead of hardcoded constants

## Learning Outcomes
- Multi-sensor interfacing (digital, analog, single-wire protocol)
- Priority-based embedded decision architecture
- Hysteresis design to prevent output chattering
- Non-blocking (`millis()`-based) embedded timing
- I2C peripheral interfacing (LCD)
- End-to-end project documentation and GitHub portfolio practice

## Author

**Abhishek Basu** — Embedded Systems Student
GitHub: [`DevAbhay2003`](https://github.com/DevAbhay2003) · LinkedIn: [abhishek-basu-68b1b1342](https://www.linkedin.com/in/abhishek-basu-68b1b1342)

## License

MIT License — free to use and modify for learning purposes.
