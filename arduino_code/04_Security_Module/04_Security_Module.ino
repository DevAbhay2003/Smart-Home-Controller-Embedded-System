/*
  Module D: Security Alert Module
  -----------------------------------
  Objective: When security mode is armed (via a switch) and the PIR
  detects motion, trigger a latched alarm (buzzer + red LED) with a
  Serial "INTRUDER ALERT" message. Disarming clears the alert.

  Wiring:
    PIR OUT           -> Digital Pin 2
    Security switch   -> Digital Pin 12 (INPUT_PULLUP; LOW = armed)
    Buzzer            -> Digital Pin 7
    Red LED           -> Digital Pin 8 (through 220ohm resistor)
    Green LED         -> Digital Pin 9 (through 220ohm resistor)

  Behavior: once triggered while armed, the alert stays "latched"
  (keeps sounding) until security mode is switched off - a common,
  simple alarm pattern so a single brief motion isn't missed.
*/

const int PIR_PIN = 2;
const int SECURITY_SW = 12;
const int BUZZER_PIN = 7;
const int RED_LED_PIN = 8;
const int GREEN_LED_PIN = 9;

bool intruderAlert = false;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(SECURITY_SW, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, HIGH);
  Serial.println("Security Module starting...");
}

void loop() {
  bool securityMode = (digitalRead(SECURITY_SW) == LOW);
  bool motion = (digitalRead(PIR_PIN) == HIGH);

  if (securityMode && motion) {
    intruderAlert = true;
  } else if (!securityMode) {
    intruderAlert = false;
  }

  digitalWrite(BUZZER_PIN, intruderAlert ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, intruderAlert ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, intruderAlert ? LOW : HIGH);

  Serial.print("Security: ");
  Serial.print(securityMode ? "ARMED" : "DISARMED");
  Serial.print("  Motion: ");
  Serial.print(motion ? "YES" : "NO");
  Serial.print("  Status: ");
  Serial.println(intruderAlert ? "INTRUDER ALERT" : "SAFE");

  delay(200);
}
