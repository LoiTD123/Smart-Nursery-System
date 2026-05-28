#include "config.h"

void controlPump(int soil) {
  PlantProfile p = plants[plantClass];

  if (soil > p.high) digitalWrite(RELAY1, RELAY_ON);
  else if (soil < p.low) digitalWrite(RELAY1, RELAY_OFF);
}