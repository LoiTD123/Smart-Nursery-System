#include <WiFi.h>
#include <HTTPClient.h>
#include "config.h"

void connectWiFi() {
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi OK");
  Serial.println(WiFi.localIP());

  Serial.print("RSSI: ");
  Serial.println(WiFi.RSSI());
}

int sendClass(int cls) {

  HTTPClient http;
  http.begin(serverUrl);

  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String data = "class=" + String(cls);

  int code = http.POST(data);

  if (code <= 0) {
    Serial.println("Retry...");
    delay(100);
    code = http.POST(data);
  }

  http.end();
  return code;
}