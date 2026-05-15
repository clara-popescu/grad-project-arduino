#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVOMIN 150
#define SERVOMAX 600

// ---------------- delta time ----------------
unsigned long dt;
unsigned long lastMs;

// ---------------- pulse state ----------------
bool pulseActive = false;
int activeServo = -1;
unsigned long pulseTimer = 0;

const unsigned long HOLD_TIME = 200;

// ---------------- setup ----------------
void setup() {
  Serial.begin(9600);

  pwm.begin();
  pwm.setPWMFreq(50);

  randomSeed(analogRead(0));
}

// ---------------- start pulse ----------------
void startPulse(int servo) {
  activeServo = servo;
  pulseActive = true;
  pulseTimer = 0;

  // fire immediately
  pwm.setPWM(activeServo, 0, SERVOMAX);
}

// ---------------- update pulse ----------------
void updatePulse(unsigned long dt) {
  pulseTimer += dt;

  if (pulseTimer >= HOLD_TIME) {
    pwm.setPWM(activeServo, 0, SERVOMIN);
    pulseActive = false;
  }
}

// ---------------- loop ----------------
void loop() {

  // delta time
  unsigned long now = millis();
  dt = now - lastMs;
  lastMs = now;

  // serial trigger (iPad)
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();
    msg.toLowerCase();

    if (msg == "touch" && !pulseActive) {
      int servo = random(0, 2);
      startPulse(servo);
    }
  }

  // update pulse timing
  if (pulseActive) {
    updatePulse(dt);
  }
}