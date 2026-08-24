#pragma once

#ifndef light_sensor_service_h
#define light_sensor_service_h

#include <pins_arduino.h>

class LightSensorService {
    public:
    LightSensorService(const int light_pin);

    void takeSample();
    double getAverageSample();

    private:
    // const int light_pin = A0;
    
    const unsigned int HIGHEST_LIGHT_INTENSITY = 0;
    const unsigned int LOWEST_LIGHT_INTENSITY = 850;
    const static size_t LIGHT_ARRAY_SIZE = 10;

    int m_light_pin = 0;
    unsigned int m_light_sample_array[LIGHT_ARRAY_SIZE] = {};
    unsigned short m_index = 0;
};

#endif