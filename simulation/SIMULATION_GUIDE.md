# Virtual Simulation Guide (No Hardware Required)

This project is fully runnable **without any physical hardware** using
[Wokwi](https://wokwi.com) (recommended, free, browser-based, supports
Arduino UNO + ESP32 and has PIR + DHT22 in its component library).

## Step 1: Create the project
Go to wokwi.com -> New Project -> "Arduino Uno". Paste
`smart_home_controller.ino`.

## Step 2: Add PIR sensor
Add "PIR Motion Sensor" from parts panel. Wire: VCC -> 5V, GND -> GND,
OUT -> Digital Pin 2. Click the sensor during simulation to trigger
motion.

## Step 3: Add LDR (simulated analog input)
Wokwi has a native "LDR" part. Wire it in a voltage divider: 5V -> LDR
-> A0 -> 10k resistor -> GND. Click-drag on the LDR during simulation
to change brightness.

## Step 4: Add DHT22
Add "DHT22" from parts panel. Wire: VCC -> 5V, GND -> GND, DATA ->
Digital Pin 4. In Library Manager, add `DHT sensor library` (Adafruit)
and its `Adafruit Unified Sensor` dependency. Click the DHT22 part
during simulation to set a custom temperature.

## Step 5: Add LEDs for Light and Fan
Green/Yellow LED (simulated light) -> Digital Pin 5 (+220ohm resistor)
-> GND. Blue/White LED (simulated fan) -> Digital Pin 6 (+220ohm
resistor) -> GND.

## Step 6: Add buzzer
Buzzer -> Digital Pin 7 -> GND.

## Step 7: Add LCD
Add "LCD1602" (I2C variant). Wire: VCC -> 5V, GND -> GND, SDA -> A4,
SCL -> A5. Add `LiquidCrystal I2C` library.

## Step 8: Add manual switches
Add 3 "Slide Switch" or "Pushbutton" parts for: manual light, manual
fan, security mode. Wire each: one side -> the assigned digital pin
(10, 11, 12), other side -> GND (code uses `INPUT_PULLUP`, so LOW =
active/pressed).

## Step 9-10: Connect everything + paste code
Cross-check every wire against `circuit_diagram/circuit_diagram.md`,
then paste the full `smart_home_controller.ino`.

## Step 11: Start simulation
Click the green "Play" button, open the Serial Monitor.

## Step 12-13: Simulate darkness + motion -> verify Light ON
Drag the LDR value down (dark) and click the PIR sensor (motion).
Expect: Serial prints `Light: ON`, LCD shows `L:ON`.

## Step 14: Increase temperature -> verify Fan ON
Click the DHT22 and set temperature above 30C.
Expect: Serial prints `Fan: ON`.

## Step 15-16: Enable security + trigger motion -> verify alarm
Flip the security switch (armed), then trigger the PIR.
Expect: buzzer sounds, red LED on, LCD shows "INTRUDER ALERT!".

## Step 17: Enable manual mode -> verify override
Flip the manual light/fan switches and confirm light/fan turn ON
regardless of LDR/temperature/motion state.

## Demonstration Scenarios (map directly to test cases)

| # | Scenario | Inputs | Expected Output | Screenshot to capture |
|---|----------|--------|--------------------|---------------------------|
| 1 | Bright room, no motion | LDR bright, no PIR trigger | Light OFF, Fan per temp, Security SAFE | `05_bright_room.png` |
| 2 | Dark room + motion | LDR dark, PIR triggered | Light ON | `06_dark_room_motion.png` |
| 3 | High temperature | DHT set >30C | Fan ON | `09_high_temp_fan_on.png` |
| 4 | Normal temperature | DHT set <28C | Fan OFF | (part of `04_temp_normal.png`) |
| 5 | Security ON + motion | Security switch armed, PIR triggered | Buzzer ON, red LED ON, LCD "INTRUDER ALERT" | `11_intruder_alert.png` |
| 6 | Manual override ON | Manual switches active | Light/Fan forced ON regardless of automation | `14_manual_override.png` |

## No-simulator fallback
Run `simulation/python_smart_home_simulator.py` to see the exact same
automation logic (light, fan hysteresis, security, manual-override
priority) executed against all 6 scenarios above, purely in Python -
no Arduino IDE or circuit simulator needed.

## What Serial Monitor should display
```
Temperature: 29.5 C
Room: DARK
Motion: DETECTED
Light: ON
Fan: OFF
Security: SAFE
-----------------------------
```

## What LCD should display
```
T:29.5C L:ON
Fan:OFF Sec:OFF
```
or, during an alert:
```
INTRUDER ALERT!
Fan:OFF Sec:ON
```
