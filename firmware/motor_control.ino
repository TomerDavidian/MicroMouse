#include <MX1508.h>
#include <Encoder.h>

#define MOTOR_PIN_A1 9
#define MOTOR_PIN_B1 10
#define MOTOR_PIN_A2 5
#define MOTOR_PIN_B2 6
#define PWM_PINS1 2  // Number of PWM pins used for the motor
#define PWM_PINS2 2

#include <MPU6050_tockn.h>
#include <Wire.h>

MPU6050 mpu6050(Wire);

int dir = 0;

int sensorPin_FR = A0;
int sensorPin_FL = A1;
int sensorPin_R = A2;
int sensorPin_L = A3;

int sensorDioPin_FR = 0;
int sensorDioPin_FL = 1;
int sensorDioPin_R = 2;
int sensorDioPin_L = 3;

int combined = 0;
int raw = 0;
int environment = 0;
int sense = 0;

float abs_angle = 0;//-45<abs_angle<45

float heading = 0;
unsigned long lastTime = 0;


MX1508 motor1R(MOTOR_PIN_A1, MOTOR_PIN_B1, FAST_DECAY, PWM_PINS1);
MX1508 motor2L(MOTOR_PIN_A2, MOTOR_PIN_B2, FAST_DECAY, PWM_PINS2);

int counter1 = 0;
int counter2 = 0;
int rotation1 = 0;
int rotation2 = 0;
float distance1 = 0;
float distance2 = 0;
int oldPosition1 = 0;
int oldPosition2 = 0;
int tic = 7;

static int pwmValue = 100;

Encoder myEnc1(11, 12);
Encoder myEnc2(7, 8);
//   avoid using pins with LEDs attached

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
  Serial.println("MPU6050 Ready");

  pinMode(sensorDioPin_FR, OUTPUT);
  pinMode(sensorDioPin_FL, OUTPUT);
  pinMode(sensorDioPin_R, OUTPUT);
  pinMode(sensorDioPin_L, OUTPUT);

}
  
void loop() {

}
void setWheelDirection(int dir , int pwm) {
  mpu6050.update();
	switch(dir) {

		case 0:// Foward
      motor1R.motorGo(pwm);  // Set the motor speed and direction
      motor2L.motorGo(pwm);
		break;
		
		case 1:// Right
      Abs_angle(dir);
      while(abs(abs_angle) < 90){
        motor1R.motorGo(0.4 * pwm);  // Set the motor speed and direction
        motor2L.motorGo(pwm);
        Abs_angle(dir);
      }
		break;
		
		case 2:// Back
      motor1R.motorGo(-pwm);  // Set the motor speed and direction
      motor2L.motorGo(-pwm);
		break;
		
		case 3:// Left
      Abs_angle(dir);
      while(abs(abs_angle) < 90){
        motor1R.motorGo(pwm);  // Set the motor speed and direction
        motor2L.motorGo(0.4 * pwm);
        Abs_angle(dir);
      }
		break;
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
}//סופר סיבובי גלגל וערך של האנקודר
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
  
  //Serial.print("Heading: ");
  //Serial.print(heading);
  //Serial.println(" degrees");
  
  lastTime = currentTime;
}//בודק כיוון
/*void Move_Control_GYRO(int heading , int pwm , int dir){
  abs_angle = heading - dir * 90;
  if(left>right){
    motor1R.motorGo(pwm);  // Set the motor speed and direction
    motor2L.motorGo(pwm * (1 -|abs_angle| / 150));
  }
  else if(right>left){
    motor1R.motorGo(pwm * (1 -|abs_angle| / 150));  // Set the motor speed and direction
    motor2L.motorGo(pwm);
  }
  else(){

  }
}//לא טוב*/
void Check_dir(){
  GYRO_check();
  if(heading < 45 || heading >= 315){
    dir = 0;
  }
  else if(45 <= heading < 135){
    dir = 1;
  }
  else if(135 <= heading < 225){
    dir = 2;
  }
  else if(225 <= heading < 315){
    dir = 3;
  }
}//בודק כיוון נסיעה
void Move_Control_Dist(){
  
}
void ir_sensor(int sense){
  switch(sense) {
		
		case 0:// Front Right
      digitalWrite(sensorDioPin_FR, HIGH);
      delay(10);
      combined = analogRead(sensorPin_FR);
      digitalWrite(sensorDioPin_FR, LOW);
      delay(10);
      environment = analogRead(sensorPin_FR);  
      raw = combined - environment;
      Serial.println(raw);
      delay(500);
		break;
		
		case 1:// Front Left
      digitalWrite(sensorDioPin_FL, HIGH);
      delay(10);
      combined = analogRead(sensorPin_FL);
      digitalWrite(sensorDioPin_FL, LOW);
      delay(10);
      environment = analogRead(sensorPin_FL);  
      raw = combined - environment;
      Serial.println(raw);
      delay(500);
		break;
		
		case 2:// Right
      digitalWrite(sensorDioPin_R, HIGH);
      delay(10);
      combined = analogRead(sensorPin_R);
      digitalWrite(sensorDioPin_R, LOW);
      delay(10);
      environment = analogRead(sensorPin_R);  
      raw = combined - environment;
      Serial.println(raw);
      delay(500);
		break;
		
		case 3:// Left
      digitalWrite(sensorDioPin_L, HIGH);
      delay(10);
      combined = analogRead(sensorPin_L);
      digitalWrite(sensorDioPin_L, LOW);
      delay(10);
      environment = analogRead(sensorPin_L);  
      raw = combined - environment;
      Serial.println(raw);
      delay(500);
		break;
	}

}//בודק ערך IR
void Abs_angle(int dir){
  GYRO_check();
  abs_angle = heading - dir * 90;
}//מגדיר זווית אבסולוטית