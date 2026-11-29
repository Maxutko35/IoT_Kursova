#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Wokwi-GUEST";
const char* pass = "";

const char* url = "https://script.google.com/macros/s/AKfycbxDbbmfM8OLtpYAH8Y2ajVk-0SQtzZAjNm_V1nSklYpIQid0pUFDv9ap-ijCt-b0m2b/exec";

int ldr = 34;
int lamp = 4;
int thr = 2000; 

unsigned long last_m = 0;
unsigned long del = 10000; 

void setup() {
  Serial.begin(115200);
  pinMode(ldr, INPUT);
  pinMode(lamp, OUTPUT);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void loop() {
  if ((millis() - last_m) > del) {
    if (WiFi.status() == WL_CONNECTED) {
      
      int lvl = analogRead(ldr);
      String st = "OFF";

      if (lvl < thr) {
        digitalWrite(lamp, HIGH);
        st = "ON";
      } else {
        digitalWrite(lamp, LOW);
        st = "OFF";
      }

      String data = "{\"lightingLevel\":" + String(lvl) + ",\"lampStatus\":\"" + st + "\"}";

      HTTPClient http;
      http.begin(url);
      http.addHeader("Content-Type", "application/json");

      int code = http.POST(data);
      
      if (code > 0) {
        Serial.println(code);
      }
      http.end();
      
    }
    last_m = millis();
  }
}