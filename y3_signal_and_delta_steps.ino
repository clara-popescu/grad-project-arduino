// delta time tutorial: https://wiki.cci.arts.ac.uk/books/how-to-guides/page/using-delta-time-breaking-free-of-delay-in-arduino-programming
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define SERVOMIN 150
#define SERVOMAX 600

// delta time ----------------
unsigned long dt;
unsigned long lastMs;

// pulse state ----------------
bool pulseActive = false;
int activeServo = -1;
unsigned long pulseTimer = 0;

// const unsigned long HOLD_TIME = 200;
unsigned long sweepTime = 0;
const unsigned long SWEEP_DURATION = 2000; // 1 second sweep


void setup() {
  Serial.begin(9600);

  pwm.begin();
  pwm.setPWMFreq(50);

  randomSeed(analogRead(0));
}

// start pulse ----------------
void startPulse(int servo) {
  activeServo = servo;
  pulseActive = true;

  sweepTime = 0;

  // fire immediately
  pwm.setPWM(activeServo, 0, SERVOMAX);
}

// update pulse ----------------
void updatePulse(unsigned long dt) {
  sweepTime += dt;

  float t = (float)sweepTime / SWEEP_DURATION;
  if (t > 1.0) t = 1.0;

  float easedT = t * t;
  int angle = SERVOMIN + (SERVOMAX - SERVOMIN) * easedT;

  pwm.setPWM(activeServo, 0, angle);

  if (sweepTime >= SWEEP_DURATION) {
    pwm.setPWM(activeServo, 0, SERVOMIN);
    pulseActive = false;
  }
}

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