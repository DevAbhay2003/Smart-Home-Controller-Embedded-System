# Test Results Log

Fill in as you run each test case from `docs/TESTING_STRATEGY.md`.

| Test ID | Input | Expected Output | Actual Output | Pass/Fail | Screenshot |
|---------|-------|--------------------|-------------------|-----------|--------------|
| T01 | Bright room, no motion |T |T |P |\05_bright_room |
| T02 | Dark room, no motion |T |T |P |\06_dark_room |
| T03 | Dark room + motion |T |T |P  |07_motion_detected
| T04 | Motion clears, wait timeout |T |T |P |08_light_on |
| T05 | Temperature > 30C |T |T |P |09_high_temp |
| T06 | Temperature < 28C |T |T |P |10_low_temp |
| T07 | Temperature 28-30C |T |T |P |15_mid_28-30 |
| T08 | Security OFF |T |T|P |\06_dark_room |
| T09 | Security ON, no motion |T |T |P |11_security_enabled |
| T10 | Security ON + motion |T |T |P |12_intruder_alert |
| T11 | Manual light override |T |T |P |14_mannual override |
| T12 | Manual fan override |T |T |P |14_mannual_overide |
| T13 | DHT sensor failure |F |F |P | |
| T14 | Rapid sensor changes |F |F |P | |
| T15 | System reset |T |T |P |02_wokwi_circuit |
