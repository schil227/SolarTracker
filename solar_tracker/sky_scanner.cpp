#include "sky_scanner.h"
#include <Arduino.h>
#include <string.h>

SkyScanner::SkyScanner(
    LightSensorService light_sensor_service,
    ServoMotorService servo_motor_service
    ) : m_light_sensor_service(light_sensor_service), 
        m_servo_motor_service(servo_motor_service){};

void SkyScanner::scanAndMoveToPosition(){
    m_servo_motor_service.goToStep(0);

    unsigned int step = m_servo_motor_service.getStep();
    unsigned int last_step = 999; // TODO: make not dumb
    double best_sample = 1000.0; // Lower is better
    unsigned int best_step = 0;
    
    Serial.println("[scanAndMoveToPosition] Starting");

    while(step != last_step){ // while we've not reached the final step
        for(int i = 0; i < 10; i++){
            m_light_sensor_service.takeSample();
            delay(5);
        }
        
        auto sample = m_light_sensor_service.getAverageSample();
        
        if(sample < best_sample){
            best_sample = sample;
            best_step = step;            
        }

        last_step = step;
        step = m_servo_motor_service.stepUp();
        Serial.println("Step: " + String(step) + ", lastStep: " + String(last_step) + " , Sample: " + String(sample) + ", Best Step: " + String(best_step) + " Best Sample: " + String(best_sample));
        delay(100); // Can probably be reduced, need to do the actual math
    }

    m_servo_motor_service.goToStep(best_step);

    Serial.println("[scanAndMoveToPosition] Best Step: " + String(best_sample));
    delay(300);
}