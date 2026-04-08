//calibration.cpp
#include "calibration.h"
#include "config.h"
#include "status.h"
#include <EEPROM.h>


static int irWhite[NUM_SENSORS];
static int irBlack[NUM_SENSORS];



/* Minimum valid spread between white and black */
#define MIN_CAL_SPREAD 25


void loadCalibration() {

  int addr = 0;

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.get(addr, irWhite[i]); addr += sizeof(int);
    EEPROM.get(addr, irBlack[i]); addr += sizeof(int);
  }
}


bool isCalibrationValid() {

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {

    int w = irWhite[i];
    int b = irBlack[i];

    /* Basic sanity */
    if (w <= 0 || b <= 0) {
      return false;
    }

    /* Must have sufficient contrast */
    if ((b - w) < MIN_CAL_SPREAD) {
      return false;
    }
  }
  return true;
}


int getCalWhite(uint8_t index) {
  if (index >= NUM_SENSORS) return 0;
  return irWhite[index];
}

int getCalBlack(uint8_t index) {
  if (index >= NUM_SENSORS) return 0;
  return irBlack[index];
}
