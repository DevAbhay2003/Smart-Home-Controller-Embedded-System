/*
  Module A1: PIR Motion Sensor
  ------------------------------
  Objective: Read the PIR sensor's digital output and print
  motion state changes to Serial Monitor.

  Wiring:
    PIR VCC -> 5V
    PIR GND -> GND
    PIR OUT -> Digital Pin 2

  Note: Most PIR modules need 20-60 seconds to "settle" after power-
  on before readings stabilize. Adjust the sensitivity/time-delay
  potentiometers on the module if it triggers too often or too rarely.

  How to verify: wave your hand in front of the sensor - Serial
  Monitor should print "Motion DETECTED" then "Motion cleared".
*/

const int PIR_PIN = 2;
bool lastState = false;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  Serial.println("PIR Motion Sensor Module starting...");
  Serial.println("(allow 20-60s for sensor to settle)");
}

void loop() {
  bool motion = (digitalRead(PIR_PIN) == HIGH);

  if (motion != lastState) {
    lastState = motion;
    Serial.println(motion ? "Motion DETECTED" : "Motion cleared");
  }

  delay(100);
}
