#include <MX1508.h>
#include <Encoder.h>

#define MOTOR_PIN_A1 9
#define MOTOR_PIN_B1 10
#define MOTOR_PIN_A2 5
#define MOTOR_PIN_B2 6
#define PWM_PINS1 2  // Number of PWM pins used for the motor
#define PWM_PINS2 2

MX1508 motor1(MOTOR_PIN_A1, MOTOR_PIN_B1, FAST_DECAY, PWM_PINS1);
MX1508 motor2(MOTOR_PIN_A2, MOTOR_PIN_B2, FAST_DECAY, PWM_PINS2);

int counter1 = 0;
int counter2 = 0;
int rotation1 = 0;
int rotation2 = 0;
float distance1 = 0;
float distance2 = 0;
int button_sate = 0;
int oldPosition1 = 0;
int oldPosition2 = 0;
int tic = 7;

Encoder myEnc1(7, 8);
Encoder myEnc2(2, 3);
//   avoid using pins with LEDs attached

void setup() {
  Serial.begin(9600);
  Serial.println("Basic Encoder Test:");
  //pinMode(motor2A, OUTPUT);
  //pinMode(motor2B, OUTPUT);
  pinMode(4, INPUT_PULLUP);
}
void controlMotor(int pwm) {
  motor1.motorGo(pwm);  // Set the motor speed and direction
  motor2.motorGo(pwm);
  }
void loop()
{
  static int pwmValue = 100;
  controlMotor(pwmValue);
  button_sate = digitalRead(4);
  while (button_sate == HIGH) {
    controlMotor(pwmValue);
    enc_check();
    button_sate = digitalRead(4);
  }
  while (button_sate == LOW) {
    controlMotor(-pwmValue);
    enc_check();
    button_sate = digitalRead(4);
  }
}

void enc_check(){
  int newPosition1 = myEnc1.read(); // Check for rotation
  int newPosition2 = myEnc2.read();
  if(newPosition1 > oldPosition1)       // If its forward...
  {
    counter1++;       // Increment the counter
    Serial.print("1:");
    Serial.println(counter1);
    if(counter1 % tic == 0){
        rotation1++;
        Serial.print("rotations1:");
        Serial.println(rotation1);
        distance1 = distance1 + 75.4;
        Serial.print("distance1:");
        Serial.println(distance1);
      }
  }
  else if(oldPosition1 > newPosition1) // If its backward...
  {
    counter1--;       // Decrement the counter
    Serial.print("1:");
    Serial.println(counter1);
    if(counter1 % tic == 0){
      rotation1--;
      Serial.print("rotations1:");
      Serial.println(rotation1);
      distance1 = distance1 - 75.4;
      Serial.print("distance1(mm):");
      Serial.println(distance1);
      }
  }
  if(newPosition2 > oldPosition2)       // If its forward...
  {
    counter2++;       // Increment the counter
    Serial.print("2:");
    Serial.println(counter2);
    if(counter2 % tic == 0){
        rotation2++;
        Serial.print("rotations2:");
        Serial.println(rotation2);
        distance2 = distance2 + 75.4;
        Serial.print("distance2:");
        Serial.println(distance2);
      }
  }
  else if(oldPosition2 > newPosition2) // If its backward...
  {
    counter2--;       // Decrement the counter
    Serial.print("2:");
    Serial.println(counter2);
    if(counter2 % tic == 0){
      rotation2--;
      Serial.print("rotations2:");
      Serial.println(rotation2);
      distance2 = distance2 - 75.4;
      Serial.print("distance2(mm):");
      Serial.println(distance2);
      }
  }
  newPosition1 == oldPosition1;
  newPosition2 == oldPosition2;
}
void GYRO_check(){
  unsigned long currentTime = millis();
  float deltaTime = (currentTime - lastTime) / 1000.0; // Convert to seconds
  
  // Get rotation rate around x-axis (yaw)
  float yawRate = mpu6050.getGyroX();
  
  // Update heading
  heading += yawRate * deltaTime;
  
  // Normalize heading to 0-360 degrees
  while (heading < 0) heading += 360;
  while (heading >= 360) heading -= 360;
  
  Serial.print("Heading: ");
  Serial.print(heading);
  Serial.println(" degrees");
  
  lastTime = currentTime;
}