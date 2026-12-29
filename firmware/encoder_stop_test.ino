#include <MX1508.h>
#include <Encoder.h>

#define MOTOR_PIN_A 9
#define MOTOR_PIN_B 10
#define PWM_PINS 2  // Number of PWM pins used for the motor

MX1508 motor(MOTOR_PIN_A, MOTOR_PIN_B, FAST_DECAY, PWM_PINS);
int counter = 0;
int rotation = 0;
int distance = 0;
int button_sate = 0;
int oldPosition = 0;

Encoder myEnc(7, 8);
//   avoid using pins with LEDs attached

void setup() {
  Serial.begin(9600);
  Serial.println("Basic Encoder Test:");
  //pinMode(motor2A, OUTPUT);
  //pinMode(motor2B, OUTPUT);
  pinMode(4, INPUT_PULLUP);
}
void controlMotor(int pwm) {
  motor.motorGo(pwm);  // Set the motor speed and direction
  }
void loop()
{
  static int pwmValue = 150;
  controlMotor(-pwmValue);
  enc_check();
  //button_sate = digitalRead(4);
}

void enc_check(){
  int newPosition = myEnc.read(); // Check for rotation
  if(newPosition > oldPosition)       // If its forward...
  {
    counter++;       // Increment the counter
    Serial.println(counter);
    if(counter % 50 == 0){
      controlMotor(0);
      delay(1000);
      }
  }
  else if(oldPosition > newPosition) // If its backward...
  {
    counter--;       // Decrement the counter
    Serial.println(counter);
    if(counter % 50 == 0){
      controlMotor(0);
      delay(1000);
      
      }
  }
  newPosition = oldPosition;
}


