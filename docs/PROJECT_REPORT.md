# Project Report: Smart Home Controller

## Abstract
This project presents an embedded systems prototype for a smart home
controller that automates lighting and fan control based on
environmental sensing (motion and ambient light for lighting,
temperature for the fan), provides a motion-triggered security alarm
in an armed mode, and supports manual override of automatic
behavior. It is implemented on Arduino UNO/ESP32 and demonstrated
both on real hardware and via virtual simulation (Wokwi and a Python
model), making it accessible to students without hardware access.

## Introduction
Home automation reduces energy waste and improves convenience and
safety by letting appliances respond to real conditions (presence,
light, temperature) rather than requiring constant manual control.
This project implements a compact, low-cost version of that concept
as a hands-on embedded systems learning exercise.

## Problem Statement
Manually operating lights, fans, and security systems is inefficient
and error-prone (lights left on in empty rooms, fans running in cool
conditions, no automated intrusion detection). An embedded controller
that senses conditions and applies rules — while still allowing
manual control when needed — addresses this.

## Objectives
- Interface PIR, LDR, and temperature sensors with a microcontroller
- Implement automatic lighting based on motion + darkness
- Implement temperature-based fan control with hysteresis
- Implement a motion-triggered security alarm
- Support manual override with defined priority over automation
- Display live system status on an LCD
- Provide both hardware and hardware-free (simulated) demonstrations

## Existing System
Most conventional homes rely on manually operated switches with no
automated response to occupancy, ambient light, or temperature, and
no automated intrusion detection beyond dedicated (often expensive)
alarm systems.

## Proposed System
A single microcontroller reads PIR, LDR, and temperature sensors plus
manual/security switches, applies a fixed priority of security >
manual override > automatic rules, and drives simulated light/fan
outputs, a buzzer, and status LEDs, with results shown on an LCD and
logged via Serial.

## Components
Arduino UNO/ESP32, PIR motion sensor, LDR + resistor, DHT11/DHT22,
LEDs (simulating light/fan/status), buzzer, 16x2 I2C LCD, push
button/slide switches, breadboard, jumper wires, USB power. Full
details in `circuit_diagram/circuit_diagram.md`.

## Software Requirements
Arduino IDE, `LiquidCrystal I2C` library, `DHT sensor library`
(Adafruit) + `Adafruit Unified Sensor` dependency, optionally
Wokwi (browser-based) for simulation, Python 3 for the standalone
simulator.

## Hardware Requirements
See the Hardware Components table in `README.md` and the wiring table
in `circuit_diagram/circuit_diagram.md`. Not mandatory — the project
is fully demonstrable via Wokwi or the Python simulator.

## System Architecture
See the architecture diagram and input/output/threshold/control-logic
tables in `README.md` and `circuit_diagram/circuit_diagram.md`.

## Circuit Design
See `circuit_diagram/circuit_diagram.md` for the full pin mapping and
wiring table.

## Working Principle
The microcontroller polls PIR, LDR, and DHT sensors on a fixed
interval, evaluates security logic first (highest priority, latched
until disarmed), then manual override (forces an appliance ON if
active), then automatic rules (motion+darkness for light with a
no-motion timeout; temperature hysteresis for the fan). Results
update the LCD and Serial Monitor and drive the light/fan/buzzer/LED
outputs.

## Algorithm (summary)
```
loop:
  read PIR, LDR, DHT (rate-limited)
  read manual + security switches
  if security_mode and motion: intruderAlert = true
  elif not security_mode: intruderAlert = false
  if not intruderAlert:
    light = manual_light_active ? ON : automatic_light_rule()
    fan   = manual_fan_active   ? ON : automatic_fan_rule()
  drive outputs (light, fan, buzzer, LEDs)
  update LCD + Serial every fixed interval
```

## Flowchart
```
Start -> Read Sensors -> Security Check -> [Alert? -> Buzzer+RedLED+LCD]
                                        -> [No Alert -> Manual switch active? 
                                             -> Yes: force appliance ON
                                             -> No: apply automatic rule]
                       -> Update LCD + Serial -> loop
```

## Source Code Explanation
See inline comments in `arduino_code/smart_home_controller/smart_home_controller.ino`
and the standalone module sketches (01-06), each focused on one
subsystem (PIR, LDR+light, fan+hysteresis, security, manual override,
display) with its own explanatory header comment.

## Simulation
See `simulation/SIMULATION_GUIDE.md` (Wokwi steps for all 6
demonstration scenarios) and `simulation/python_smart_home_simulator.py`
(hardware-free logic verification).

## Testing
See `docs/TESTING_STRATEGY.md` for the full 15-case test matrix and
`reports/test_results.md` for recorded results.

## Results
All 6 demonstration scenarios (bright/no-motion, dark/motion, high
temp, normal temp, armed intrusion, manual override) were verified
against the Python simulator's automation logic and are reproducible
in Wokwi or on hardware; see `reports/test_results.md` once filled in
with your own run results.

## Applications
Smart homes, smart buildings/offices, hotel room automation, basic
security monitoring, energy-saving automation demonstrations.

## Advantages
Low cost, beginner-friendly, modular (each rule can be tested
independently), works without physical hardware via simulation,
demonstrates a realistic priority-based control architecture.

## Limitations
Uses simulated/low-voltage loads rather than real appliances; fixed
(not adaptive) thresholds; no persistent logging or remote
connectivity in the base (Option B) build; DHT11 has limited
accuracy/resolution compared to DHT22 or dedicated industrial sensors.

## Future Scope
Add Wi-Fi/BLE connectivity and a mobile/web dashboard (Option C),
integrate real relays for mains appliances (with proper safety
isolation), add data logging and energy-usage tracking, add
adjustable thresholds via a UI instead of hardcoded constants.

## Conclusion
This project demonstrates a complete, prioritized embedded control
system — sensing, decision logic, actuation, and status reporting —
built from fundamental embedded concepts (GPIO, ADC, I2C, threshold
and state logic) and is fully reproducible with or without physical
hardware.
