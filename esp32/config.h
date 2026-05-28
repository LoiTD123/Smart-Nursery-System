#ifndef CONFIG_H
#define CONFIG_H

#include <WebServer.h>

// WIFI
const char* ssid = "Thac Anh";
const char* password = "ThacAnh220104";

// NTP
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 7 * 3600;
const int daylightOffset_sec = 0;

// RELAY
#define RELAY1 27
#define RELAY2 26
#define SOIL_PIN 34

#define RELAY_ON  HIGH
#define RELAY_OFF LOW

// GLOBAL
extern WebServer server;

extern int plantClass;
extern String plantName;
extern bool lightState;
extern bool autoMode;

// STRUCT
struct PlantProfile {
  const char* name;
  int low;
  int high;
};

extern PlantProfile plants[2];

#endif