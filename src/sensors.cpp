//sensors.cpp
#include "sensors.h"
#include "config.h"
#include "status.h"
#include "calibration.h"

uint8_t blackCount;
float leftBlack, centerBlack, rightBlack,totalBlack,lasterror = 0.0f;

static const uint8_t IR_PINS[NUM_SENSORS] = {A0,A1,A2,A3,A4,A5};

/* ================= INTERNAL STORAGE ================= */
static int   irRaw[NUM_SENSORS];
static float irNorm[NUM_SENSORS];

/* Weighted positions (locked) */
static const int8_t IR_WEIGHTS[NUM_SENSORS] = { -3, -2, -1, 1, 2, 3 };

// INIT
 
void initSensors() {

  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(IR_PINS[i], INPUT);
  }
}

// READ RAW
void readIRSensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    irRaw[i] = analogRead(IR_PINS[i]);
 }
}

// NORMALIZE (using calibration)
 
void normalizeIRSensors() {

  for (int i = 0; i < NUM_SENSORS; i++) {

    int w = getCalWhite(i);
    int b = getCalBlack(i);

    if (b <= w) {
      irNorm[i] = 0.0f;
      continue;
    }

    float v = (float)(irRaw[i] - w) / (float)(b - w);
    irNorm[i] = constrain(v, 0.0f, 1.0f);
  }

}
// SENSOR BITS (7-bit pattern)
 
void updateSensorBits() {

  uint8_t bits = 0;
  blackCount = 0;
  leftBlack = rightBlack = centerBlack = 0.0f;

  for (int i = 0; i < NUM_SENSORS; i++) {
    if (irNorm[i] > BLACK_TH) {

      bits |= (1 << (NUM_SENSORS - 1 - i));
      blackCount++;

    }
  }
    centerBlack = irNorm[3] + irNorm[2];
    leftBlack   = irNorm[0] + irNorm[1];
    rightBlack  = irNorm[4] + irNorm[5];
    totalBlack = leftBlack + rightBlack + centerBlack;
  
  setIRBits(bits);
}

// WEIGHTED ERROR (FOLLOW ONLY)

float computeWeightedError() {

  float sum = 0.0f;
  float acc = 0.0f;

  for (int i = 0; i < NUM_SENSORS; i++) {
    sum += irNorm[i] * IR_WEIGHTS[i];
    acc += irNorm[i];
  }

  float err = (acc < 0.001f) ? 0.0f : (sum / acc) / 3.0f;

  if (err < -0.05f)      setLastLineSide(SIDE_LEFT);
else if (err > 0.05f) setLastLineSide(SIDE_RIGHT);


  // Single-stage low-pass filter
  static float errFiltered = 0.0f;
  errFiltered = 0.85f * errFiltered + 0.15f * err;

  return errFiltered;
}

float lineConfidence() {
  float acc = 0;
  for (int i = 0; i < NUM_SENSORS; i++) acc += irNorm[i];
  return acc/NUM_SENSORS; 
}

uint8_t getBlackCount() { return blackCount; }
float getLeftBlack()   { return leftBlack; }
float getCenterBlack() { return centerBlack; }
float getRightBlack()  { return rightBlack; }
float getTotalBlack()  { return totalBlack; }


