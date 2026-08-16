# GitHub Upload Strategy

## Repository Setup

**Repository name:** `Smart-Home-Controller-Embedded-System`

**Description:**
> Embedded smart home automation controller using Arduino/ESP32 with
> motion-based lighting, temperature-based fan control, manual
> override, and security alert functionality.

**Topics/Tags:**
`embedded-systems` `arduino` `esp32` `smart-home` `home-automation`
`pir-sensor` `dht11` `sensors` `embedded-c` `automation`
`microcontroller`

## Exact Git Commands

```bash
cd Smart-Home-Controller-Embedded-System
git init
git add .
git commit -m "Initial project setup"

git branch -M main
git remote add origin <repository-url>
git push -u origin main
```

Then, as you build each phase, commit incrementally:

```bash
git add .
git commit -m "Add PIR motion detection"
git push

git add .
git commit -m "Implement LDR based automatic lighting"
git push

git add .
git commit -m "Add temperature based fan control"
git push

git add .
git commit -m "Implement security alert system"
git push

git add .
git commit -m "Add manual override functionality"
git push

git add .
git commit -m "Complete smart home simulation"
git push

git add .
git commit -m "Add testing results and documentation"
git push
```

## What to Accompany Each Commit

| Commit | Files | Screenshot/Proof |
|--------|-------|----------------------|
| "Add PIR motion detection" | `arduino_code/01_PIR_Motion/` | Serial Monitor motion log |
| "Implement LDR based automatic lighting" | `arduino_code/02_LDR_Automatic_Light/` | Serial Monitor LDR + light log |
| "Add temperature based fan control" | `arduino_code/03_Temperature_Fan_Control/` | Serial Monitor temp/fan log |
| "Implement security alert system" | `arduino_code/04_Security_Module/` | Serial Monitor + buzzer/red LED photo |
| "Add manual override functionality" | `arduino_code/05_Manual_Override/` | Serial Monitor override log |
| "Complete smart home simulation" | `arduino_code/smart_home_controller/`, `simulation/`, `circuit_diagram/` | Full Wokwi circuit screenshot |
| "Add testing results and documentation" | `docs/`, `reports/test_results.md`, `README.md` | Test results table, README preview |
