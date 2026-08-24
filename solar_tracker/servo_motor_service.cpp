#include "servo_motor_service.h"
#include <Arduino.h>

ServoMotorService::ServoMotorService(const int motor_pin) 
    : m_motor_pin(motor_pin){
    pinMode(m_motor_pin, OUTPUT);
};

unsigned int ServoMotorService::getStep(){
    return m_current_step;
}

unsigned int ServoMotorService::stepUp(){
    m_current_step++;

    adjustStepValue();
    setMotorDuty();

    return m_current_step;
}

unsigned int ServoMotorService::stepDown(){
    m_current_step--;

    adjustStepValue();
    setMotorDuty();

    return m_current_step;
}

void ServoMotorService::goToStep(unsigned int step){
    m_current_step = step;

    adjustStepValue();
    setMotorDuty();

    return m_current_step;
}

void ServoMotorService::adjustStepValue(){
    if(m_current_step < STEP_MIN){
        m_current_step = STEP_MIN;
    } else if (m_current_step > STEP_MAX){
        m_current_step = STEP_MAX;
    }
}

void ServoMotorService::setMotorDuty(){
    auto duty = (m_current_step * STEP_SIZE) + MIN_SERVO;

    analogWrite(m_motor_pin, duty);
}