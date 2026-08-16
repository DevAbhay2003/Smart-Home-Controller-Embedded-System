/*
  ================================================================
  Smart Home Controller - Embedded Systems Project
  Complete Integrated Firmware (Arduino UNO / ESP32 compatible)
  ================================================================

  STUDENT / SIMULATION NOTE:
  This firmware drives LEDs and a buzzer as SAFE, low-voltage
  stand-ins for real appliances (light bulb, fan, alarm). Do NOT
  wire this directly to mains AC appliances. If you want a
  hardware-relay demo, drive the relay's control coil (low-voltage
  side) from the Arduino pin, and NEVER handle the mains side
  yourself unless supervised by a qualified instructor.

  MODULES IMPLEMENTED IN THIS FILE:
    A. Sensor Module        - PIR, LDR, DHT temperature reading
    B. Automatic Light      - motion + darkness -> light ON, timeout OFF
    C. Fan Control          - temperature threshold + hysteresis
    D. Security Module      - security mode + motion -> alarm
    E. Manual Override      - switches take priority over automation
    F. Display Module       - 16x2 I2C LCD status output
    G. Serial Monitor       - full status line every update

  HARDWARE (Option B - Recommended):
    - Arduino UNO or ESP32
    - PIR motion sensor      -> digital pin 2
    - LDR (voltage divider)  -> analog pin A0
    - DHT11/DHT22            -> digital pin 4
    - Light LED (sim. bulb)  -> digital pin 5
    - Fan LED (sim. fan)     -> digital pin 6
    - Buzzer                 -> digital pin 7
    - Red alert LED          -> digital pin 8
    - Green status LED       -> digital pin 9
    - Manual light switch    -> digital pin 10 (INPUT_PULLUP)
    - Manual fan switch      -> digital pin 11 (INPUT_PULLUP)
    - Security mode switch   -> digital pin 12 (INPUT_PULLUP)
    - 16x2 I2C LCD           -> SDA/SCL

  LIBRARIES REQUIRED:
    - Wire.h                 (built-in)
    - LiquidCrystal_I2C.h    ("LiquidCrystal I2C" by Frank de Brabander)
    - DHT.h                  ("DHT sensor library" by Adafruit,
                               plus "Adafruit Unified Sensor" dependency)
  ================================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ---------------- Pin Configuration ----------------
const int PIR_PIN          = 2;
const int LDR_PIN          = A0;
const int DHT_PIN          = 4;
const int LIGHT_PIN        = 5;   // simulated room light
const int FAN_PIN          = 6;   // simulated fan
const int BUZZER_PIN       = 7;
const int RED_LED_PIN      = 8;   // alert LED
const int GREEN_LED_PIN    = 9;   // safe/status LED
const int MANUAL_LIGHT_SW  = 10;  // INPUT_PULLUP: LOW = pressed/active
const int MANUAL_FAN_SW    = 11;  // INPUT_PULLUP
const int SECURITY_SW      = 12;  // INPUT_PULLUP: LOW = security mode ON

#define DHT_TYPE DHT11   // change to DHT22 if that's what you have

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // change to 0x3F if needed

// ---------------- Thresholds (student-configurable) ----------------
const int   LDR_DARK_THRESHOLD   = 400;   // below this analog value = "dark" (tune to your LDR/resistor)
const float FAN_ON_TEMP          = 30.0;  // deg C
const float FAN_OFF_TEMP         = 28.0;  // deg C (hysteresis gap prevents rapid on/off)
const unsigned long LIGHT_TIMEOUT_MS = 8000; // auto-off after this long with no motion

// ---------------- State Variables ----------------
bool motionDetected   = false;
bool roomDark          = false;
float temperatureC     = 0.0;
bool dhtReadOk          = false;

bool lightState         = false;
bool fanState            = false;
bool securityMode        = false;
bool intruderAlert       = false;

unsigned long lastMotionTime = 0;
unsigned long lastSensorPoll = 0;
const unsigned long SENSOR_POLL_INTERVAL_MS = 250;

unsigned long lastDisplayUpdate = 0;
const unsigned long DISPLAY_INTERVAL_MS = 1000;

unsigned long lastDhtRead = 0;
const unsigned long DHT_READ_INTERVAL_MS = 2000; // DHT11 shouldn't be polled faster than ~1-2s

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(MANUAL_LIGHT_SW, INPUT_PULLUP);
  pinMode(MANUAL_FAN_SW, INPUT_PULLUP);
  pinMode(SECURITY_SW, INPUT_PULLUP);

  digitalWrite(LIGHT_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);

  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Home Ctrl");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear();

  Serial.println(F("=== Smart Home Controller ==="));
  Serial.println(F("Educational prototype - simulated loads only"));
}

void loop() {
  unsigned long now = millis();

  // ---- A. Sensor Module ----
  if (now - lastSensorPoll >= SENSOR_POLL_INTERVAL_MS) {
    lastSensorPoll = now;
    readSensors(now);
  }

  // ---- Read manual + security switches (active LOW) ----
  bool manualLightActive = (digitalRead(MANUAL_LIGHT_SW) == LOW);
  bool manualFanActive   = (digitalRead(MANUAL_FAN_SW) == LOW);
  securityMode            = (digitalRead(SECURITY_SW) == LOW);

  // ---- D. Security Module (highest priority) ----
  applySecurityLogic();

  // ---- E. Manual Override (next priority, only if security not alerting) ----
  if (!intruderAlert) {
    if (manualLightActive) {
      lightState = true;                 // manual switch forces light ON
    } else {
      applyAutomaticLightLogic(now);      // otherwise automatic rule applies
    }

    if (manualFanActive) {
      fanState = true;                    // manual switch forces fan ON
    } else {
      applyAutomaticFanLogic();
    }
  }

  digitalWrite(LIGHT_PIN, lightState ? HIGH : LOW);
  digitalWrite(FAN_PIN, fanState ? HIGH : LOW);

  // ---- F + G. Display + Serial ----
  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL_MS) {
    lastDisplayUpdate = now;
    updateDisplay();
    printSerialStatus();
  }
}

// ---------------- A. Sensor Module ----------------
void readSensors(unsigned long now) {
  // PIR: HIGH = motion detected
  motionDetected = (digitalRead(PIR_PIN) == HIGH);
  if (motionDetected) {
    lastMotionTime = now;
  }

  // LDR: lower analog reading = darker room (typical divider wiring)
  int ldrValue = analogRead(LDR_PIN);
  roomDark = (ldrValue < LDR_DARK_THRESHOLD);

  // DHT temperature, rate-limited
  if (now - lastDhtRead >= DHT_READ_INTERVAL_MS) {
    lastDhtRead = now;
    float t = dht.readTemperature();
    if (!isnan(t)) {
      temperatureC = t;
      dhtReadOk = true;
    } else {
      dhtReadOk = false; // sensor read failed this cycle; keep last good value
    }
  }
}

// ---------------- B. Automatic Light Module ----------------
// Rule: motion + dark -> ON. No motion for LIGHT_TIMEOUT_MS -> OFF.
void applyAutomaticLightLogic(unsigned long now) {
  if (motionDetected && roomDark) {
    lightState = true;
  } else if (now - lastMotionTime > LIGHT_TIMEOUT_MS) {
    lightState = false;
  }
  // else: keep current state (grace period after motion before timing out)
}

// ---------------- C. Fan Control Module ----------------
// Hysteresis: ON above FAN_ON_TEMP, OFF below FAN_OFF_TEMP, else unchanged.
void applyAutomaticFanLogic() {
  if (!dhtReadOk) return; // don't change fan state on a bad sensor read

  if (temperatureC > FAN_ON_TEMP) {
    fanState = true;
  } else if (temperatureC < FAN_OFF_TEMP) {
    fanState = false;
  }
}

// ---------------- D. Security Module ----------------
void applySecurityLogic() {
  if (securityMode && motionDetected) {
    intruderAlert = true;
  } else if (!securityMode) {
    intruderAlert = false;
  }
  // NOTE: once triggered, intruderAlert stays latched until security
  // mode is turned off (typical simple alarm behavior for a demo).

  digitalWrite(BUZZER_PIN, intruderAlert ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, intruderAlert ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, intruderAlert ? LOW : HIGH);
}

// ---------------- F. Display Module ----------------
void updateDisplay() {
  lcd.setCursor(0, 0);
  if (intruderAlert) {
    lcd.print("INTRUDER ALERT! ");
  } else {
    lcd.print("T:");
    lcd.print(dhtReadOk ? String(temperatureC, 1) : String("--"));
    lcd.print("C L:");
    lcd.print(lightState ? "ON " : "OFF");
    lcd.print(" ");
  }

  lcd.setCursor(0, 1);
  lcd.print("Fan:");
  lcd.print(fanState ? "ON " : "OFF");
  lcd.print(" Sec:");
  lcd.print(securityMode ? "ON " : "OFF");
}

// ---------------- G. Serial Monitor Module ----------------
void printSerialStatus() {
  Serial.print(F("Temperature: "));
  Serial.print(dhtReadOk ? String(temperatureC, 1) : String("N/A"));
  Serial.println(F(" C"));

  Serial.print(F("Room: "));
  Serial.println(roomDark ? F("DARK") : F("BRIGHT"));

  Serial.print(F("Motion: "));
  Serial.println(motionDetected ? F("DETECTED") : F("NONE"));

  Serial.print(F("Light: "));
  Serial.println(lightState ? F("ON") : F("OFF"));

  Serial.print(F("Fan: "));
  Serial.println(fanState ? F("ON") : F("OFF"));

  Serial.print(F("Security: "));
  Serial.println(intruderAlert ? F("INTRUDER ALERT") : (securityMode ? F("ARMED") : F("SAFE")));

  Serial.println(F("-----------------------------"));
}
