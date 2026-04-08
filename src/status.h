//status.h
#pragma once
#include <Arduino.h>

// SYSTEM MODES 

extern uint32_t runStartTime;


enum SystemMode {
  BOOTING,
  READY,
  RUNNING,
  FINISHED
};

//BEHAVIORS

enum Behavior {
FOLLOWING,
CENTERING,
SEARCHING,
PUSHING,
CURLING,
STOP
};

struct PID {
  float kp, ki, kd;
  float integral;
  float lastErr;
  uint32_t lastTime;  
  int base;
};


float pidCompute(PID &pid, float err);

/* ================= LINE SIDE ==================== */
enum LineSide {
  SIDE_UNKNOWN = 0,
  SIDE_LEFT    = -1,
  SIDE_RIGHT   =  1
};

/* ================= SYSTEM STATUS =================*/

struct SystemStatus {
  // system
  SystemMode  systemMode;
  Behavior    behavior;
  uint8_t     irBits;        // 7-bit pattern
  LineSide    lineSide;
};

/* ============== GLOBAL INSTANCE ================= */
extern SystemStatus SYS;

/* ============== LIFECYCLE ====================== */
void systemStatusInit();

/* ============== SETTERS ========================= */
void setSystemMode(SystemMode m);
void setBehavior(Behavior b);

void setLastLineSide(LineSide s);
void setIRBits(uint8_t bits);

/* ============== GETTERS ========================= */
SystemMode  getSystemMode();
Behavior    getBehavior();
LineSide    getLastLineSide();
uint8_t     getIRBits();

