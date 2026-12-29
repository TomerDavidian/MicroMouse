#include <Servo.h>

Servo myServo;
const int servoPin = 11; // פין החיבור לסרוו
int Spd = 255;
const int enb = 3;  
const int in4 = 4;  
const int in3 = 5;  
const int in2 = 8;  
const int in1 = 9;  
const int ena = 10; 

void setup() {
  myServo.attach(servoPin); // הגדרת הסרוו

  pinMode(ena, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enb, OUTPUT);
}

void loop() {

    // מנוע א'
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(ena, Spd); // מהירות (0-255)

  // מנוע ב'
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enb, Spd); // מהירות (0-255)

  // נותנים להם לנסוע במשך 2 שניות
  delay(2000); 

  myServo.write(0);
  delay(500); // המתנה של שנייה אחת (1000 מילישניות)

  // מעבר לזווית 180
  myServo.write(70);

  delay(500);

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  analogWrite(ena, 0);

  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  analogWrite(enb, 0);

    // ממתינים שנייה אחת לפני שמתחילים מחדש
  delay(2000);
}
