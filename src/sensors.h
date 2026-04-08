//sensors.h
#pragma once
#include <Arduino.h>

extern uint8_t blackCount;
extern float leftBlack, centerBlack, rightBlack,totalBlack,lasterror;



/* ================= INIT ================= */
void initSensors();

/* ================= READ & PROCESS ================= */
void readIRSensors();
void normalizeIRSensors();
void updateSensorBits();


/* ================= ERROR ================= */
float computeWeightedError();

float lineConfidence();

uint8_t getBlackCount();
float getLeftBlack();
float getCenterBlack();
float getRightBlack();
float getTotalBlack();
