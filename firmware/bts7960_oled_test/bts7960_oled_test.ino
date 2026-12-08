#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// SH1106 128x64 I2C OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define I2C_ADDRESS 0x3C

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ESP32 -> BTS7960 H-Bridge Pinout
const int RPWM_PIN = 25; // Forward PWM
const int LPWM_PIN = 26; // Reverse PWM
const int R_EN_PIN = 18; // Forward Half-Bridge Enable
const int L_EN_PIN = 19; // Reverse Half-Bridge Enable

// ESP32 Arduino Core v3.x LEDC PWM settings
const int PWM_FREQ = 5000; // 5 kHz
const int PWM_RES  = 8;    // 8-bit duty (0 - 255)

void updateDisplay(const String &state, int speed);
void motorForward(int speed);
void motorReverse(int speed);
void motorStop();

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22); // SDA = GPIO 21, SCL = GPIO 22
  if (!display.begin(I2C_ADDRESS, true)) {
    Serial.println(F("SH1106 OLED allocation failed (check SDA/SCL and 0x3C address)"));
    for (;;) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println("BTS7960 Bench Test");
  display.println("OLED Initialized!");
  display.display();
  delay(1000);

  pinMode(R_EN_PIN, OUTPUT);
  pinMode(L_EN_PIN, OUTPUT);
  digitalWrite(R_EN_PIN, HIGH);
  digitalWrite(L_EN_PIN, HIGH);

  ledcAttach(RPWM_PIN, PWM_FREQ, PWM_RES);
  ledcAttach(LPWM_PIN, PWM_FREQ, PWM_RES);
  motorStop();
}

void loop() {
  for (int speed = 0; speed <= 255; speed += 5) {
    motorForward(speed);
    delay(50);
  }
  delay(1000);

  motorStop();
  delay(1000);

  for (int speed = 0; speed <= 255; speed += 5) {
    motorReverse(speed);
    delay(50);
  }
  delay(1000);

  motorStop();
  delay(2000);
}

void motorForward(int speed) {
  ledcWrite(RPWM_PIN, speed);
  ledcWrite(LPWM_PIN, 0);
  updateDisplay("FORWARD", speed);
}

void motorReverse(int speed) {
  ledcWrite(RPWM_PIN, 0);
  ledcWrite(LPWM_PIN, speed);
  updateDisplay("REVERSE", speed);
}

void motorStop() {
  ledcWrite(RPWM_PIN, 0);
  ledcWrite(LPWM_PIN, 0);
  updateDisplay("STOPPED", 0);
}

void updateDisplay(const String &state, int speed) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("BTS7960 Motor Control");
  display.drawFastHLine(0, 10, 128, SH110X_WHITE);

  display.setCursor(0, 20);
  display.print("Status:");
  display.setTextSize(2);
  display.setCursor(0, 32);
  display.println(state);

  display.setTextSize(1);
  display.setCursor(0, 52);
  display.print("Speed: ");
  display.print(speed);
  display.print(" / 255");
  display.display();
}
