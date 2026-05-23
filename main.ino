#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_RESET -1

#define LM35_PIN 34
#define FAN_PIN 25
#define BUZZER_PIN 26

#define TEMP_WARNING 45.0
#define TEMP_CRITICAL 55.0

#define PWM_CHANNEL 0
#define PWM_FREQ 5000
#define PWM_RESOLUTION 8

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);

float readTemperature() {
  int raw = analogRead(LM35_PIN);
  float voltage = (raw / 4095.0) * 3.3;
  float tempC = voltage * 100.0;
  return tempC;
}

void setFanSpeed(int percent) {
  int duty = (percent / 100.0) * 255;
  ledcWrite(PWM_CHANNEL, duty);
}

void updateDisplay(float temp, String status) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Battery Monitor");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(temp, 1);
  display.println(" C");
  display.setTextSize(1);
  display.setCursor(0, 48);
  display.println(status);
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  ledcSetup(PWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(FAN_PIN, PWM_CHANNEL);
  setFanSpeed(0);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true);
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  float temp = readTemperature();

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" C");

  if (temp >= TEMP_CRITICAL) {
    setFanSpeed(100);
    digitalWrite(BUZZER_PIN, HIGH);
    updateDisplay(temp, "CRITICAL ALERT!");
  } else if (temp >= TEMP_WARNING) {
    setFanSpeed(70);
    digitalWrite(BUZZER_PIN, LOW);
    updateDisplay(temp, "WARNING: Cooling");
  } else {
    setFanSpeed(0);
    digitalWrite(BUZZER_PIN, LOW);
    updateDisplay(temp, "Normal");
  }

  delay(1000);
}
