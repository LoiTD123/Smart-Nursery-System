#include "config.h"
#include "time.h"

bool lightState = false;

int getHour() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return -1;
  return timeinfo.tm_hour;
}

void updateLight() {
  int h = getHour();
  if (h == -1) return;

  if (h >= 19 || h < 4) lightState = true;
  else lightState = false;
}

void controlLight() {
  digitalWrite(RELAY2, lightState ? RELAY_ON : RELAY_OFF);
}