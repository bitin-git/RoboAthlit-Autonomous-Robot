//main.cpp
#include <Arduino.h>
#include "calibration.h"
#include "status.h"
#include "indicators.h"
#include "sensors.h"
#include "Motor.h"
#include "behaviors.h"

uint32_t runStartTime = 0;


void setup() {
  Serial.begin(115200);
  systemStatusInit();
  initSensors();
  initIndicators();
  
  leftMotor.begin();
  rightMotor.begin();
setSystemMode(RUNNING);
}

void loop() {

  // static bool readyConsumed = false; // 🔒 ensures one-time transition

  // if (getSystemMode() == READY && !readyConsumed) {

  //     updateIndicators();
    
  //   if (digitalRead(BUTTON_PIN_1) == LOW) {
  //     delay(30); // debounce
  //     if (digitalRead(BUTTON_PIN_1) == LOW) {

  //       readyConsumed = true;     // ❗ lock READY forever
  //       setSystemMode(RUNNING);
  //       runStartTime = millis();
  //     }
  //   }
  //   return;
  // }

  if (getSystemMode() == RUNNING) {
    readIRSensors();
    normalizeIRSensors();
    updateSensorBits();
    runBehavior();
    updateIndicators();
   
  }

  if (getSystemMode() == FINISHED) {
    runstop();
    updateIndicators();
    return;
  }
}
