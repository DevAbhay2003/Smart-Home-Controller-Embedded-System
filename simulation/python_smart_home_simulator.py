"""
Python Smart Home Simulator
------------------------------
For students WITHOUT hardware access. Reimplements the same
automation rules as the Arduino firmware (automatic light,
temperature-based fan with hysteresis, security alarm, manual
override priority) and runs them through the 6 demonstration
scenarios described in the README, printing the resulting state.

Run:
    python3 python_smart_home_simulator.py
"""

from dataclasses import dataclass

LDR_DARK_THRESHOLD = 400
FAN_ON_TEMP = 30.0
FAN_OFF_TEMP = 28.0


@dataclass
class Inputs:
    ldr_value: int          # lower = darker
    motion: bool
    temperature_c: float
    security_mode: bool
    manual_light: bool
    manual_fan: bool


class SmartHomeController:
    def __init__(self):
        self.light_state = False
        self.fan_state = False
        self.intruder_alert = False

    def step(self, inp: Inputs):
        room_dark = inp.ldr_value < LDR_DARK_THRESHOLD

        # ---- Security logic (highest priority) ----
        if inp.security_mode and inp.motion:
            self.intruder_alert = True
        elif not inp.security_mode:
            self.intruder_alert = False

        if self.intruder_alert:
            # while alarming, automation/manual control is suppressed
            return self.status(room_dark)

        # ---- Manual override (next priority) ----
        if inp.manual_light:
            self.light_state = True
        else:
            # ---- Automatic light rule ----
            if inp.motion and room_dark:
                self.light_state = True
            elif not inp.motion:
                self.light_state = False

        if inp.manual_fan:
            self.fan_state = True
        else:
            # ---- Automatic fan rule (hysteresis) ----
            if inp.temperature_c > FAN_ON_TEMP:
                self.fan_state = True
            elif inp.temperature_c < FAN_OFF_TEMP:
                self.fan_state = False

        return self.status(room_dark)

    def status(self, room_dark):
        return {
            "room": "DARK" if room_dark else "BRIGHT",
            "light": "ON" if self.light_state else "OFF",
            "fan": "ON" if self.fan_state else "OFF",
            "security": "INTRUDER ALERT" if self.intruder_alert else "SAFE",
        }


SCENARIOS = [
    ("Bright room + no motion",
     Inputs(ldr_value=800, motion=False, temperature_c=25.0,
            security_mode=False, manual_light=False, manual_fan=False)),
    ("Dark room + motion",
     Inputs(ldr_value=200, motion=True, temperature_c=25.0,
            security_mode=False, manual_light=False, manual_fan=False)),
    ("High temperature",
     Inputs(ldr_value=800, motion=False, temperature_c=33.0,
            security_mode=False, manual_light=False, manual_fan=False)),
    ("Normal temperature",
     Inputs(ldr_value=800, motion=False, temperature_c=25.0,
            security_mode=False, manual_light=False, manual_fan=False)),
    ("Security mode ON + motion (intruder)",
     Inputs(ldr_value=800, motion=True, temperature_c=25.0,
            security_mode=True, manual_light=False, manual_fan=False)),
    ("Manual override ON (forces light+fan ON)",
     Inputs(ldr_value=800, motion=False, temperature_c=25.0,
            security_mode=False, manual_light=True, manual_fan=True)),
]


if __name__ == "__main__":
    print("Smart Home Controller - Python Simulator")
    print("Educational prototype - simulated loads only\n")

    controller = SmartHomeController()
    for name, inputs in SCENARIOS:
        result = controller.step(inputs)
        print(f"Scenario: {name}")
        print(f"  Inputs -> LDR={inputs.ldr_value} Motion={inputs.motion} "
              f"Temp={inputs.temperature_c}C Security={inputs.security_mode} "
              f"ManualLight={inputs.manual_light} ManualFan={inputs.manual_fan}")
        print(f"  Result -> Room={result['room']} Light={result['light']} "
              f"Fan={result['fan']} Security={result['security']}\n")
