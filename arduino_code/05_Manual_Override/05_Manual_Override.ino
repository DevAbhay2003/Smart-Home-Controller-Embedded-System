/*
  Module E: Manual Override Module
  ------------------------------------
  Objective: Demonstrate that a manual switch can force an appliance
  ON regardless of what the automatic logic (simulated here as
  always "wanting" the light OFF) would otherwise decide - i.e. the
  manual switch takes priority.

  Wiring:
    Manual light switch -> Digital Pin 10 (INPUT_PULLUP; LOW = pressed)
    Light LED            -> Digital Pin 5 (through 220ohm resistor)

  Priority order demonstrated in the full integrated sketch:
    1. Security alert (highest - always wins)
    2. Manual override (next - forces appliance state)
    3. Automatic rules (lowest - only apply if neither above is active)
*/

const int MANUAL_LIGHT_SW = 10;
const int LIGHT_PIN = 5;

void setup() {
  Serial.begin(9600);
  pinMode(MANUAL_LIGHT_SW, INPUT_PULLUP);
  pinMode(LIGHT_PIN, OUTPUT);
  Serial.println("Manual Override Module starting...");
}

void loop() {
  bool manualActive = (digitalRead(MANUAL_LIGHT_SW) == LOW);

  // Automatic logic placeholder: pretend it always wants light OFF
  bool automaticWantsLight = false;

  bool lightState = manualActive ? true : automaticWantsLight;
  digitalWrite(LIGHT_PIN, lightState ? HIGH : LOW);

  Serial.print("Manual switch: ");
  Serial.print(manualActive ? "ACTIVE (override)" : "inactive");
  Serial.print("  -> Light: ");
  Serial.println(lightState ? "ON" : "OFF");

  delay(300);
}
