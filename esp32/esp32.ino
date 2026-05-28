#include "config.h"

void setup() {
  Serial.begin(115200);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);

  connectWiFi();
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  initLCD();
  initServer();
}

void loop() {

  server.handleClient();

  int soil = readSoil();

  if (autoMode) {
    controlPump(soil);
    updateLight();
    controlLight();
  }

  updateLCD(soil);

  delay(500);
}