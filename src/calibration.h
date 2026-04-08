//calibration.h
#pragma once
#include <Arduino.h>

/* ================= LOAD & VALIDATE ================= */
void loadCalibration();
bool isCalibrationValid();

/* ================= ACCESSORS ================= */
int getCalWhite(uint8_t index);
int getCalBlack(uint8_t index);
