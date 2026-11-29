#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

const char* ssid = "Wokwi-GUEST";
const char* pass = "";
const char* url = "https://script.google.com/macros/s/AKfycbxDbbmfM8OLtpYAH8Y2ajVk-0SQtzZAjNm_V1nSklYpIQid0pUFDv9ap-ijCt-b0m2b/exec";

int led = 2;
unsigned long last_m = 0;
unsigned long del = 10000;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  pinMode(led, OUTPUT);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting...");

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  lcd.clear();
  lcd.print("WiFi Connected!");
}

void loop() {
  if ((millis() - last_m) > del) {
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      http.begin(url);
      http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
      
      int code = http.GET();

      if (code > 0) {
        String payload = http.getString();
        DynamicJsonDocument doc(1024);
        DeserializationError err = deserializeJson(doc, payload);

        if (!err) {
          int lvl = doc["lightingLevel"];
          String st = doc["lampStatus"].as<String>();

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Light: ");
          lcd.print(lvl);

          lcd.setCursor(0, 1);
          lcd.print("Lamp: ");
          lcd.print(st);

          if (st == "ON") {
            digitalWrite(led, HIGH);
          } else {
            digitalWrite(led, LOW);
          }
        }
      }
      http.end();
    }
    last_m = millis();
  }
}