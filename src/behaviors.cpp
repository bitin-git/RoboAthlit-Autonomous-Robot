// behaviors.cpp
#include "behaviors.h"
#include "status.h"
#include "sensors.h"
#include "Motor.h"

Behavior selectBehavior() {

  static Behavior last = FOLLOWING;

  //  Finish has absolute priority
  if (isFinished()) {
    last = STOP;
    return STOP;
  }

  // Hard lost line
  if (getIRBits() == 0 || lineConfidence() < 0.1f) {
    last = SEARCHING;
    return SEARCHING;
  }


  // Strong center → FOLLOW
  if (getCenterBlack() > 0.10f) {
    last = FOLLOWING;
    return FOLLOWING;
  }

  // Stay FOLLOWING unless clearly off-center
  if (last == FOLLOWING && getCenterBlack() > 0.55f) {
    return FOLLOWING;
  }

  // Otherwise → CENTERING
  last = CENTERING;
  return CENTERING;
}


 void runBehavior() {

  Behavior next = selectBehavior();
  setBehavior(next);

  switch (next)
  {
    case FOLLOWING: runFollow(); break;
    case CENTERING: runCenter(); break;
    case SEARCHING: runSearch(); break;
    case STOP:      runstop()  ; break;
  }
}


void runFollow()
{ 

  

  if (getTotalBlack() < 0.25f) {
    setBehavior(SEARCHING);
    return;
  }

  static PID pid = {0.9f,0.0f,0.22f,0,0,0,180};
  float err = computeWeightedError();
  float alpha = 0.85;
  static float ferr = 0.0f;
  ferr = alpha * ferr + (1 - alpha) * err;

  
  float corr = pidCompute(pid, ferr);

  corr = constrain(corr, -80, 80);

  setMotor(pid.base - corr, pid.base + corr);
}

void runCenter()
{
  

if (getCenterBlack() > 0.6f) {
    
   setBehavior(FOLLOWING);
    return;
  }

  if (getTotalBlack() < 0.3f) {
    setBehavior(SEARCHING);
    return;
  }

  static PID pid = {1.4f,0.0f,0.35f,0,0,0,140};
  float err = computeWeightedError();
  
  float corr = pidCompute(pid,err);

  corr = constrain(corr, -110, 110);

  setMotor(pid.base - corr, pid.base + corr);
}

void runSearch() {

  // Exit condition
  if (getCenterBlack()> 0.65f) {
    setBehavior(FOLLOWING);
    return;
  }

  int spinPWM = 110;

  if (getLastLineSide() == SIDE_LEFT) {
    setMotor(-spinPWM, spinPWM+30);
  }
  else if (getLastLineSide() == SIDE_RIGHT) {
    setMotor(spinPWM, -spinPWM+30);
  }
  else {
    // Unknown → slow forward
    setMotor(100, 100);
  }
}


void runstop(){

  digitalWrite(STBY,LOW);
  setSystemMode(FINISHED);

}

bool isFinished() {

  if (getTotalBlack() < 5.5f) return false;
  if (getCenterBlack() < 0.9f) return false;

  static uint8_t stableCount = 0;

  if (++stableCount < 5) return false;

  return true;
}
