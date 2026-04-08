//config.h
#pragma once


   #define NUM_SENSORS 6
   #define BLACK_TH 0.55f

   

 // TB6612FNG MOTOR DRIVER PINS
 
#define AIN1 25
#define AIN2 24
#define PWMA 5

#define BIN1 27
#define BIN2 26
#define PWMB 6

#define STBY 28


// BUZZER

#define BUZZER_PIN 7

#define SOLENOID_PIN 8

#define BUTTON_PIN_1 31
#define BUTTON_PIN_2 33


// RGB LED (4-pin, COMMON CATHODE)

#define LED_R_PIN 35
#define LED_G_PIN 37
#define LED_B_PIN 39



 // OLED DISPLAY (I2C)
 
#define OLED_I2C_ADDR 0x3C

#define OLED_W 128
#define OLED_H 64

