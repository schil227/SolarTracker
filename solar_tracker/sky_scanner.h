#pragma once

#include "light_sensor_service.h"
#include "servo_motor_service.h"

class SkyScanner {
    public:
    SkyScanner(
            LightSensorService light_sensor_service,
            ServoMotorService servo_motor_service
        );

    void scanAndMoveToPosition();

    private:
    LightSensorService m_light_sensor_service;
    ServoMotorService m_servo_motor_service;
    unsigned int m_best_motor_step;
};