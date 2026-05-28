#include "config.h"

int readSoil() {
  return analogRead(SOIL_PIN);
}