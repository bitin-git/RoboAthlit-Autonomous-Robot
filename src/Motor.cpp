#include "Motor.h"

Motor leftMotor(AIN1, AIN2, PWMA);
Motor rightMotor(BIN1, BIN2, PWMB);

void setMotor(int16_t l, int16_t r) {
    l = constrain(l, -255, 255);
    r = constrain(r, -255, 255);
    leftMotor.drive(l);
    rightMotor.drive(r);
}


/* ================= MOTOR IMPLEMENTATION ================= */

Motor::Motor(uint8_t pinIn1, uint8_t pinIn2, uint8_t pinPWM)
    : _in1(pinIn1), _in2(pinIn2), _pwm(pinPWM) {}

void Motor::begin() {
    pinMode(_in1, OUTPUT);
    pinMode(_in2, OUTPUT);
    pinMode(_pwm, OUTPUT);
    pinMode(STBY, OUTPUT);       
    digitalWrite(STBY, HIGH);   
    stop();
}

void Motor::drive(int16_t pwm) {
    pwm = constrain(pwm, -255, 255);

    if (pwm > 0) {
        forward((uint8_t)pwm);
    }
    else if (pwm < 0) {
        reverse((uint8_t)(-pwm));
    }
    else {
        stop();
    }
}

void Motor::forward(uint8_t speed) {
    digitalWrite(_in1, HIGH);
    digitalWrite(_in2, LOW);
    analogWrite(_pwm, speed);
}

void Motor::reverse(uint8_t speed) {
    digitalWrite(_in1, LOW);
    digitalWrite(_in2, HIGH);
    analogWrite(_pwm, speed);
}

void Motor::stop() {
    digitalWrite(_in1, LOW);
    digitalWrite(_in2, LOW);
    analogWrite(_pwm, 0);
}

