# Circuit Diagram & Wiring Instructions

> ⚠️ For all student/simulation builds, use LEDs or other low-voltage
> loads to represent the light, fan, and alarm. Do not wire this
> directly to mains-voltage appliances.

## Text Architecture Diagram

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

## Pin Mapping Table

| Component | Pin on Arduino/ESP32 | Direction |
|-----------|------------------------|------------|
| PIR sensor OUT | Digital Pin 2 | Input |
| LDR (voltage divider) | Analog Pin A0 | Input |
| DHT11/DHT22 DATA | Digital Pin 4 | Input |
| Room light (simulated) | Digital Pin 5 | Output |
| Fan (simulated) | Digital Pin 6 | Output |
| Buzzer | Digital Pin 7 | Output |
| Red alert LED | Digital Pin 8 | Output |
| Green status LED | Digital Pin 9 | Output |
| Manual light switch | Digital Pin 10 | Input (`INPUT_PULLUP`) |
| Manual fan switch | Digital Pin 11 | Input (`INPUT_PULLUP`) |
| Security mode switch | Digital Pin 12 | Input (`INPUT_PULLUP`) |
| LCD SDA | A4 (UNO) / SDA (ESP32) | I2C data |
| LCD SCL | A5 (UNO) / SCL (ESP32) | I2C clock |

## Wiring Table

| From | Pin | To | Notes |
|------|-----|-----|-------|
| PIR sensor | VCC | 5V | Power |
| PIR sensor | GND | GND | Common ground |
| PIR sensor | OUT | Digital Pin 2 | Digital HIGH = motion |
| LDR | one leg | 5V | Voltage divider top |
| LDR | other leg | A0 + 10k resistor to GND | Voltage divider midpoint feeds A0 |
| DHT11/22 | VCC | 5V | Power |
| DHT11/22 | GND | GND | Common ground |
| DHT11/22 | DATA | Digital Pin 4 | Add 10k pull-up to 5V if module lacks one |
| Light LED / Relay IN | + | Digital Pin 5 (via 220ohm if LED) | Simulated appliance |
| Fan LED / Relay IN | + | Digital Pin 6 (via 220ohm if LED) | Simulated appliance |
| Buzzer | + | Digital Pin 7 | Security alarm |
| Red LED | + | Digital Pin 8 (via 220ohm) | Alert indicator |
| Green LED | + | Digital Pin 9 (via 220ohm) | Safe/status indicator |
| Manual light switch | one side | Digital Pin 10 | Other side to GND (INPUT_PULLUP) |
| Manual fan switch | one side | Digital Pin 11 | Other side to GND (INPUT_PULLUP) |
| Security switch | one side | Digital Pin 12 | Other side to GND (INPUT_PULLUP) |
| LCD | VCC/GND | 5V/GND | Power |
| LCD | SDA/SCL | A4/A5 | I2C bus |

## Sensor Table

| Sensor | Signal Type | Threshold Used | What it Feeds |
|--------|--------------|------------------|------------------|
| PIR | Digital (HIGH/LOW) | N/A (event-based) | Motion detection input to light + security logic |
| LDR | Analog (0-1023) | `LDR_DARK_THRESHOLD = 400` | Room brightness input to light logic |
| DHT11/22 | Digital (single-wire protocol via library) | `FAN_ON_TEMP=30C`, `FAN_OFF_TEMP=28C` | Fan control logic |

## Control Logic / Priority Table

| Priority | Logic | Behavior |
|----------|-------|-----------|
| 1 (highest) | Security | If armed + motion -> alarm; suppresses manual & automatic control while alerting |
| 2 | Manual override | If a manual switch is active, it forces that appliance ON, bypassing automatic rules |
| 3 (lowest) | Automatic rules | Light: motion+dark -> ON, timeout -> OFF. Fan: temperature hysteresis |

## Component Purpose Summary

| Component | Purpose | I/O Type | Expected Behavior |
|-----------|---------|-----------|----------------------|
| Arduino UNO/ESP32 | Central control logic | - | Runs the automation loop continuously |
| PIR sensor | Detects human presence | Digital input | HIGH when motion detected |
| LDR | Measures ambient light | Analog input | Lower reading = darker room |
| DHT11/DHT22 | Measures temperature | Digital (single-wire) | Returns current temperature in °C |
| Relay/LED (light) | Simulated room light | Digital output | ON when automatic/manual rule says so |
| Relay/LED (fan) | Simulated fan | Digital output | ON above temp threshold or via manual switch |
| Buzzer | Audible alarm | Digital output | Sounds during intruder alert |
| Red LED | Visual alert indicator | Digital output | ON during intruder alert |
| Green LED | Visual "safe" indicator | Digital output | ON when not alerting |
| Manual switches | User override input | Digital input (pull-up) | LOW when pressed/active |
| LCD 16x2 (I2C) | Status display | I2C output | Shows temp/light/fan/security status |
