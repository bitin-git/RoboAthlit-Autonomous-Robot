//status.cpp
#include "status.h"
#include "sensors.h"


//GLOBAL INSTANCE 
SystemStatus SYS;

//INIT 
void systemStatusInit() {
  SYS.systemMode         = BOOTING;
  SYS.behavior           = FOLLOWING;
  SYS.lineSide           = SIDE_UNKNOWN;
  SYS.irBits             = 0;
}

float pidCompute(PID &pid, float err) {

  uint32_t now = millis();

  if(pid.lastTime == 0){
      pid.lastTime = now;
      pid.lastErr = err;
      return 0;
  }

  float dt = (now - pid.lastTime) * 0.001f;
  pid.lastTime = now;

  pid.integral += err * dt;
  pid.integral = constrain(pid.integral, -50, 50);

  float derivative = (err - pid.lastErr) / dt;
  pid.lastErr = err;

  return pid.kp*err + pid.ki*pid.integral + pid.kd*derivative;
}



/* ============== SETTERS ========================= */
void setSystemMode(SystemMode m) {
  SYS.systemMode = m;
}

void setBehavior(Behavior b) {
  SYS.behavior = b;
}


void setLastLineSide(LineSide s) {
  SYS.lineSide = s;
}

void setIRBits(uint8_t bits) {
  SYS.irBits = bits;
}


/* ============== GETTERS ========================= */
SystemMode getSystemMode() {
  return SYS.systemMode;
}

Behavior getBehavior() {
  return SYS.behavior;
}

LineSide getLastLineSide() {
  return SYS.lineSide;
}

uint8_t getIRBits() {
  return SYS.irBits;
}



