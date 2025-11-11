#include <Arduino.h>
#include "sensors.h"
#include "config.h"

void setupSensors() {
  pinMode(HALL_SENSOR_PIN, INPUT_PULLUP);
  // ... setup pin sensor lainnya ...
}

void readAllSensors() {
  // TODO: Tulis logika pembacaan semua sensor
}