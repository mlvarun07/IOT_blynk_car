
#define BLYNK_TEMPLATE_ID "TMPL3chOrhCvH"
#define BLYNK_TEMPLATE_NAME "rc wifi"
#define BLYNK_AUTH_TOKEN "qwRHMOh00SLa3P0iicKTxqwXgdDHi4lE"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ========== WIFI CREDENTIALS ==========
char ssid[] = "varun";
char pass[] = "50007000";

// ========== L298N MOTOR PINS ==========
#define ENA 18
#define IN1 26
#define IN2 27
#define IN3 32
#define IN4 33
#define ENB 25

// ========== LED AND BUZZER ==========
#define LED_PIN 2
#define BUZZER 13

// ========== MOVEMENT VARIABLES ==========
bool forward = false;
bool backward = false;
bool left = false;
bool right = false;
bool emergencyStop = false;

int Speed = 200;

// ========== PWM SETTINGS ==========
const int freq = 1000;
const int resolution = 8;

// ========== SETUP ==========
void setup() {

  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER, LOW);

  // ESP32 Core 3.3.8 PWM
  bool pwmA = ledcAttach(ENA, freq, resolution);
  bool pwmB = ledcAttach(ENB, freq, resolution);

  if (!pwmA || !pwmB) {
    Serial.println("PWM initialization failed!");
    while (true) {
      Stop();
      delay(1000);
    }
  }

  Stop();

  Serial.println("Connecting to Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("RC Car Connected!");
}

// ========== BLYNK MOVEMENT CONTROLS ==========

BLYNK_WRITE(V12) {
  forward = param.asInt();
}

BLYNK_WRITE(V13) {
  backward = param.asInt();
}

BLYNK_WRITE(V14) {
  left = param.asInt();
}

BLYNK_WRITE(V15) {
  right = param.asInt();
}

// ========== SPEED CONTROL ==========

BLYNK_WRITE(V18) {
  Speed = constrain(param.asInt(), 0, 255);
}

// ========== BUZZER CONTROL ==========

BLYNK_WRITE(V19) {
  digitalWrite(BUZZER, param.asInt() ? HIGH : LOW);
}

// ========== LED CONTROL ==========

BLYNK_WRITE(V21) {
  digitalWrite(LED_PIN, param.asInt() ? HIGH : LOW);
}

// ========== EMERGENCY STOP ==========

BLYNK_WRITE(V22) {

  emergencyStop = param.asInt();

  if (emergencyStop) {

    forward = false;
    backward = false;
    left = false;
    right = false;

    Stop();
  }
}

// ========== DISCONNECTION SAFETY ==========

BLYNK_DISCONNECTED() {

  forward = false;
  backward = false;
  left = false;
  right = false;

  emergencyStop = false;

  Stop();

  digitalWrite(BUZZER, LOW);
}

// ========== MAIN LOOP ==========

void loop() {

  Blynk.run();

  smartcar();
}

// ========== SMART CAR CONTROL ==========

void smartcar() {

  if (!Blynk.connected()) {

    forward = false;
    backward = false;
    left = false;
    right = false;

    Stop();
    return;
  }

  if (emergencyStop) {
    Stop();
    return;
  }

  if (forward) {

    if (left && !right) {
      ForwardLeft();
    }

    else if (right && !left) {
      ForwardRight();
    }

    else {
      Forward();
    }
  }

  else if (backward) {
    Backward();
  }

  else if (left) {
    Left();
  }

  else if (right) {
    Right();
  }

  else {
    Stop();
  }
}

// ========== FORWARD ==========

void Forward() {

  ledcWrite(ENA, Speed);
  ledcWrite(ENB, Speed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ========== BACKWARD ==========

void Backward() {

  ledcWrite(ENA, Speed);
  ledcWrite(ENB, Speed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// ========== LEFT ==========

void Left() {

  ledcWrite(ENA, Speed);
  ledcWrite(ENB, Speed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ========== RIGHT ==========

void Right() {

  ledcWrite(ENA, Speed);
  ledcWrite(ENB, Speed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// ========== FORWARD LEFT ==========

void ForwardLeft() {

  ledcWrite(ENA, Speed / 2);
  ledcWrite(ENB, Speed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ========== FORWARD RIGHT ==========

void ForwardRight() {

  ledcWrite(ENA, Speed);
  ledcWrite(ENB, Speed / 2);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ========== STOP ==========

void Stop() {

  ledcWrite(ENA, 0);
  ledcWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
