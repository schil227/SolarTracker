#include "light_sensor_service.h"
#include <pins_arduino.h>
#include <Arduino.h>
#include <string.h>

LightSensorService::LightSensorService(const int light_pin) 
    : m_light_pin(light_pin){
    pinMode(m_light_pin, INPUT);
}

void LightSensorService::takeSample(){
    unsigned int sample = analogRead(m_light_pin);
    m_light_sample_array[m_index] = sample;
    m_index++;

    // Serial.println("[takeSample] value: " + String(sample) + ", array value: " + String(m_light_sample_array[m_index]));

    if(m_index >= LIGHT_ARRAY_SIZE){
        m_index = 0;
    }
}

// Random example of printing a string:
// Serial.println("Light value: " + val_string + ", min: " + String(min_light_intensity_value) + ", max: " + String(max_light_intensity_value));

double LightSensorService::getAverageSample(){
    // todo: mutex?
    unsigned int total = 0;
    unsigned int num_elements = 0;
    for(int i = 0; i < LIGHT_ARRAY_SIZE; i++){
        if(m_light_sample_array[i] == 0){ 
                // Ignore "initial" data
                continue;
        }

        total += m_light_sample_array[i];
        num_elements++;
    }
    
    // lets avoid division by zero
    if(num_elements == 0){
        Serial.println("Average light sample had no elements.");
        return 0;
    }

    auto result = (total * 1.0) / (num_elements * 1.0);

    Serial.println("Average light sample: " + String(result));

    return result;
}