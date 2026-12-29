int sensorPin = A0;
int digital = 6;
int combined = 0;
int raw = 0;
int environment = 0;

void setup() {
  Serial.begin(9600);  
  pinMode(digital, OUTPUT); 
}

void loop() {
  ir_sensor();
}
void ir_sensor(){
  digitalWrite(digital, 170);
  delay(10);
  combined = analogRead(sensorPin);
  digitalWrite(digital, 0);
  delay(10);
  environment = analogRead(sensorPin);  
  raw = combined - environment;
  Serial.println(raw);
  delay(500);
}