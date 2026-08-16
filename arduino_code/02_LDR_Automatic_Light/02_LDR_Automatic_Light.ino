/*
  Module B: LDR-Based Automatic Lighting
  -----------------------------------------
  Objective: Read the LDR (via a voltage divider) on an analog pin,
  classify the room as DARK/BRIGHT, and combine it with a simulated
  "motion" input to control a light LED.

  Wiring (LDR voltage divider):
    5V -> LDR -> A0 -> 10k resistor -> GND
    (A0 reads HIGHER when bright, LOWER when dark, with this wiring -
     if yours is reversed, just flip the threshold comparison.)

    Light LED -> Digital Pin 5 (through 220ohm resistor) -> GND

  Rule demonstrated:
    Motion detected AND room dark -> Light ON
    No motion for LIGHT_TIMEOUT_MS -> Light OFF
*/

const int LDR_PIN = A0;
const int LIGHT_PIN = 5;
const int PIR_PIN = 2; // reuse real PIR if wired, else simulate with a button

const int LDR_DARK_THRESHOLD = 400;
const unsigned long LIGHT_TIMEOUT_MS = 8000;

bool lightState = false;
unsigned long lastMotionTime = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  Serial.println("LDR Automatic Light Module starting...");
}

void loop() {
  int ldrValue = analogRead(LDR_PIN);
  bool roomDark = (ldrValue < LDR_DARK_THRESHOLD);
  bool motion = (digitalRead(PIR_PIN) == HIGH);

  unsigned long now = millis();
  if (motion) lastMotionTime = now;

  if (motion && roomDark) {
    lightState = true;
  } else if (now - lastMotionTime > LIGHT_TIMEOUT_MS) {
    lightState = false;
  }

  digitalWrite(LIGHT_PIN, lightState ? HIGH : LOW);

  Serial.print("LDR: ");
  Serial.print(ldrValue);
  Serial.print("  Room: ");
  Serial.print(roomDark ? "DARK" : "BRIGHT");
  Serial.print("  Motion: ");
  Serial.print(motion ? "YES" : "NO");
  Serial.print("  Light: ");
  Serial.println(lightState ? "ON" : "OFF");

  delay(300);
}
