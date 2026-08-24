#include <pins_arduino.h>
#include <string.h>
#include "light_sensor_service.h"
#include "servo_motor_service.h"
#include "sky_scanner.h"

// arduino-cli.exe compile -b arduino:avr:uno .
// arduino-cli.exe upload -b arduino:avr:uno -p COM3 -t .
// arduino-cli.exe monitor -b arduino:avr:uno -p COM3

int pwm_pin = 3;
const int light_pin = A0;

unsigned int MIN_SERVO = 50;
unsigned int MAX_SERVO = 255;

LightSensorService m_light_sensor_service(light_pin);
ServoMotorService m_servo_motor_service(pwm_pin);
SkyScanner m_sky_scanner(m_light_sensor_service, m_servo_motor_service);

void setup() {
  // put your setup code here, to run once:
  pinMode(pwm_pin, OUTPUT);
  
  Serial.begin(9600);

  auto timer_pin = digitalPinToTimer(pwm_pin);
  Serial.println("Timer pin: " + String(timer_pin)); //corresponds to TIMER0A (1) for pin 6, and (8) for pin 3
  // apparently, timers run from 0 to 255 (or 0 to a fixed value); so the analogWrite val probably corresponds to... that?
  // But, what speed does the timer go at? surely it must have a high-fidelity to capture the duty-cycle values
  // if the period is 255, then 1/20th of that would be ~12.75, and 2/20ths of that would be 25.5
  // but, 12-25, nothin' happens.
}

int max_light_intensity_value = 0;
int min_light_intensity_value = 600; // lol 

unsigned int readLightSensor(){
 return 0;
}

unsigned int getServoDutyFromLightPower(){
  auto light_intensity = readLightSensor();

  double light_ratio = (light_intensity * 1.0); // / (LOWEST_LIGHT_INTENSITY * 1.0);

  // Serial.println("Light ratio: " + String(light_intensity) + "/" + String(LOWEST_LIGHT_INTENSITY) + " = " + String(light_ratio));

  auto duty = MIN_SERVO + ((MAX_SERVO - MIN_SERVO) * light_ratio);

  Serial.println("Motor duty: " + String(MIN_SERVO) + " + (" + String(MAX_SERVO) + " - " + String(MIN_SERVO) + ") * " + String(light_ratio) + " = " + String(duty));

  return duty;
}

void loop() {
  
// auto duty = getServoDutyFromLightPower();

// analogWrite(pwm_pin, duty);

// under the covers, this is what analogWrite is doing:
// sbi(TCCR0A, COM0A1); // expands into TCCR0A |= COM0A1
// OCR0A = val; // set pwm duty
// break;

// COM0A1 is a bit in the timer control register A. It starts hi, and goes low, when the timer matches the OCR0A value 
  

  // val += direction; 

  // if(val == 255){
  //   direction = -1;
  // }

  // if(val == 45){
  //   direction = 1;
  // } 


  m_sky_scanner.scanAndMoveToPosition();    
  delay(20000);
}





// void lightBlinkingThing(){
//   val = 255;
//   analogWrite(pwm_pin, val);

//   delay(delay_val);

//   val = 0; 
//   analogWrite(pwm_pin, val);

//   delay(delay_val);
  
//   delay_val += (direction * 10);

//   if(delay_val <= 0){
//     direction = 1;
//   }

//   if(delay_val >= 500){
//     direction = -1;
//   }
// }
