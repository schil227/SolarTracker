#pragma once

#ifndef servo_motor_service_h
#define servo_motor_service_h

#include <pins_arduino.h>

class ServoMotorService {
    public:
    ServoMotorService(const int motor_pin);

    unsigned int stepUp();
    unsigned int stepDown();
    void goToStep(unsigned int step);
    unsigned int getStep();

    private:
    unsigned int MIN_SERVO = 50;
    unsigned int MAX_SERVO = 255;
    unsigned int STEP_SIZE = 5;
    unsigned int STEP_MIN = 0;
    unsigned int STEP_MAX = 41; // (MAX_SERVO - MIN_SERVO) / STEP_SIZE => 205 / 50 => 41

    void setMotorDuty();
    void adjustStepValue();


    int m_motor_pin = 0;
    unsigned int m_current_step = 0;
};

#endif