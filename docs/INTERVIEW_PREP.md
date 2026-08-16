# Interview Preparation

### 1. Explain your project.
I built a Smart Home Controller — an embedded system that automates
three things: lighting (turns on when it's dark and someone's
present, off after a timeout with no motion), a fan (turns on above
a temperature threshold, using hysteresis to avoid rapid switching),
and a security alarm (sounds a buzzer and lights a red LED if motion
is detected while the system is armed). It also supports manual
override switches that take priority over the automatic rules, and
shows live status on an LCD. I built it for Arduino/ESP32 and also
created a Wokwi simulation and a Python model of the same logic so it
can be demonstrated without physical hardware.

### 2. How does the PIR sensor detect motion?
A PIR (Passive Infrared) sensor detects changes in infrared radiation
in its field of view — essentially body heat moving across its
sensing zone. It outputs a simple digital HIGH when it detects
motion and LOW otherwise, so no ADC is needed for it, just a digital
read.

### 3. How does the LDR measure light level, and why do you need a resistor with it?
An LDR's resistance changes with light — lower resistance in bright
light, higher in darkness. Since the microcontroller's ADC measures
voltage, not resistance, I wire the LDR in a voltage-divider with a
fixed resistor so the midpoint voltage (read via `analogRead`) varies
with light level, and compare that value against a threshold to
classify the room as dark or bright.

### 4. Why did you use hysteresis for the fan control instead of a single threshold?
A single threshold causes the fan to rapidly switch on and off if the
temperature hovers right at that value — that's hard on relays/motors
and looks unstable. Using two thresholds (turn on above 30C, turn off
below 28C) creates a gap where the fan simply holds its current
state, which is a standard technique to prevent this "chattering."

### 5. How did you decide the priority between security, manual override, and automatic control?
Security is highest priority because safety should never be silently
overridden by convenience settings. Manual override comes next
because a user's explicit action should generally take precedence
over automated guesses. Automatic rules are the default, lowest-
priority behavior that only applies when nothing more specific is
happening.

### 6. What's the role of the relay module in a real hardware build?
A relay lets a low-voltage microcontroller pin safely switch a
higher-power or mains-voltage load by using an electromagnet to open
or close a separate, physically isolated switch contact. For student
safety, I used LEDs as stand-ins for the light/fan in the demo build,
but the same GPIO output could drive a relay's control coil in a
real installation.

### 7. How do you read temperature from a DHT sensor, and what limitations does it have?
The DHT11/DHT22 uses a single-wire digital protocol, handled by a
library (`DHT.h`), which returns temperature and humidity. DHT11 has
lower resolution and accuracy (±2°C) and a slower sampling rate
(roughly once every 1-2 seconds) than DHT22, which is a real
constraint I had to design around by not polling too fast.

### 8. What would you do if the DHT sensor gave a bad reading (NaN)?
I check `isnan()` on the reading and, if it fails, simply skip
updating the fan state that cycle rather than acting on garbage data
— the fan holds its last known-good state until a valid reading comes
in, which avoids erratic behavior from a single bad read.

### 9. How does the manual override actually take priority in your code?
The main loop checks the manual switch state first; if it's active,
the appliance is forced ON directly and the automatic rule function
for that appliance is skipped entirely for that cycle. Security is
checked even earlier and, if alerting, it bypasses both manual and
automatic logic for light/fan that cycle, enforcing the priority
order in code, not just in intent.

### 10. What would you improve or add next?
I'd add Wi-Fi connectivity (ESP32) for a mobile dashboard and remote
notifications, add data logging for energy usage, and make the
thresholds user-adjustable at runtime instead of hardcoded constants
— which is essentially the "Option C" advanced version of this
project.
