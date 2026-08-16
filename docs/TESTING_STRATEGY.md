# Testing Strategy

| Test ID | Input | Expected Output | Actual Output | Pass/Fail |
|---------|-------|--------------------|-------------------|-----------|
| T01 | Bright room, no motion | Light OFF | | |
| T02 | Dark room, no motion | Light OFF (no motion = no trigger) | | |
| T03 | Dark room + motion | Light ON | | |
| T04 | Motion clears, wait > timeout | Light OFF after `LIGHT_TIMEOUT_MS` | | |
| T05 | Temperature > 30C | Fan ON | | |
| T06 | Temperature < 28C | Fan OFF | | |
| T07 | Temperature between 28-30C | Fan holds previous state (hysteresis) | | |
| T08 | Security mode OFF | No alarm regardless of motion | | |
| T09 | Security mode ON, no motion | Status ARMED, no alarm | | |
| T10 | Security mode ON + motion | Buzzer ON, red LED ON, LCD "INTRUDER ALERT" | | |
| T11 | Manual light switch active | Light forced ON regardless of LDR/PIR | | |
| T12 | Manual fan switch active | Fan forced ON regardless of temperature | | |
| T13 | DHT sensor read failure (unplugged) | Fan state holds last good value, no crash | | |
| T14 | Rapid LDR/PIR changes (noise) | System remains stable, no erratic flicker | | |
| T15 | System reset / power cycle | Clean re-init, LCD shows startup message | | |

## Debugging Suggestions
- **PIR always HIGH or always LOW:** allow the 20-60s warm-up period;
  check the sensitivity/delay potentiometers on the module.
- **LDR values seem inverted:** confirm your voltage-divider wiring
  direction; swap the threshold comparison if needed.
- **DHT read failures:** verify pull-up resistor on DATA line, ensure
  you're not polling faster than ~1-2s, and double check `DHT_TYPE`
  matches your actual sensor (DHT11 vs DHT22).
- **LCD shows garbled characters:** confirm the I2C address (run an
  I2C scanner sketch — commonly `0x27` or `0x3F`).
- **Fan/light flickers rapidly near threshold:** confirm hysteresis
  gap (`FAN_ON_TEMP` vs `FAN_OFF_TEMP`) is wide enough for your
  sensor's noise level.
- **Alarm won't clear:** remember the alert is latched — you must
  turn OFF the security switch to reset it, by design.

## How to Run These Tests
- **On hardware:** wire per `circuit_diagram/circuit_diagram.md` and
  physically trigger each sensor/switch.
- **In Wokwi:** follow `simulation/SIMULATION_GUIDE.md` to click-drag
  the LDR/PIR/DHT and flip the switches.
- **In Python:** run `simulation/python_smart_home_simulator.py` to
  verify the automation/priority logic itself, independent of any
  hardware or circuit simulator.

Record each result in `reports/test_results.md` and save supporting
screenshots under `screenshots/` for your GitHub proof-of-work.
