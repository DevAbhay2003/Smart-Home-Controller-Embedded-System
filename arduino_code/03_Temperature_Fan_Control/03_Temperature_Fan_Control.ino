/*
  Module C: Temperature-Based Fan Control
  ------------------------------------------
  Objective: Read temperature from a DHT11/DHT22 and control a
  simulated fan LED using hysteresis (separate ON/OFF thresholds)
  to avoid rapid switching near the boundary.

  Wiring:
    DHT VCC  -> 5V
    DHT GND  -> GND
    DHT DATA -> Digital Pin 4 (add a 10k pull-up resistor to 5V if
                your module doesn't already have one built in)

    Fan LED -> Digital Pin 6 (through 220ohm resistor) -> GND

  Library required: "DHT sensor library" by Adafruit (+ "Adafruit
  Unified Sensor" dependency), installable via Library Manager.

  Why hysteresis?
    If FAN_ON and FAN_OFF used the exact same threshold, temperature
    readings hovering right at that value would cause the fan to
    rapidly flicker on/off. Using a small gap (e.g. ON at 30C, OFF at
    28C) prevents that "chattering" behavior - a common real-world
    embedded control technique.
*/

#include <DHT.h>

const int DHT_PIN = 4;
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

const int FAN_PIN = 6;
const float FAN_ON_TEMP = 30.0;
const float FAN_OFF_TEMP = 28.0;

bool fanState = false;

void setup() {
  Serial.begin(9600);
  pinMode(FAN_PIN, OUTPUT);
  dht.begin();
  Serial.println("Fan Control Module starting...");
}

void loop() {
  float temp = dht.readTemperature();

  if (!isnan(temp)) {
    if (temp > FAN_ON_TEMP) {
      fanState = true;
    } else if (temp < FAN_OFF_TEMP) {
      fanState = false;
    }
    // between FAN_OFF_TEMP and FAN_ON_TEMP: keep current state

    digitalWrite(FAN_PIN, fanState ? HIGH : LOW);

    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.print(" C  Fan: ");
    Serial.println(fanState ? "ON" : "OFF");
  } else {
    Serial.println("DHT read failed - check wiring");
  }

  delay(2000); // DHT11 shouldn't be polled faster than ~1-2s
}
