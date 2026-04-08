//behaviors.h
#pragma once

#include <Arduino.h>

/* ================= BEHAVIOR API ================= */
void runBehavior();
bool isFinished();
/* ================= INDIVIDUAL BEHAVIORS ================= */
void runFollow();
void runCenter();
void runSearch();
void runstop();  



