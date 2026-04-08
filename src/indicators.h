//indicators.h
#pragma once

void initIndicators();

/* one-shot events */
void indicateBooting();
void indicateReady();
void indicateRunning();
void indicateError();
void indicateFinish();
void updateIndicators();

