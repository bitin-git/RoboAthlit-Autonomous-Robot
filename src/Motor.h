#pragma once
#include <Arduino.h>
#include "config.h"

class Motor {
public:
    Motor(uint8_t in1, uint8_t in2, uint8_t pwm);
    void begin();
    void drive(int16_t pwm);
    void stop();

private:
    uint8_t _in1, _in2, _pwm;
    void forward(uint8_t speed);
    void reverse(uint8_t speed);
};

extern Motor leftMotor;
extern Motor rightMotor;

void setMotor(int16_t leftPWM, int16_t rightPWM);
