// Front Sensor
const int trigFront = 22;
const int echoFront = 2;

// Left Sensor
const int trigLeft = 24;
const int echoLeft = 3;

// Right Sensor
const int trigRight = 26;
const int echoRight = 18;

// IMU 
#include<Wire.h>
const int MPU=0x68; 
int16_t AcX,AcY,AcZ,Tmp,GyX,GyY,GyZ;

long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  return duration / 58;
}

void setup() {
  // Declare I/O for ultrasonics
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);

  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);

  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  Serial.begin(9600);

  // IMU
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);  
  Wire.write(0);    
  Wire.endTransmission(true);
  Serial.begin(9600);

}

void loop() {
  // ultra Sensor Read and Print
  long front = readDistanceCM(trigFront, echoFront);
  delay(50);

  long left = readDistanceCM(trigLeft, echoLeft);
  delay(50);

  long right = readDistanceCM(trigRight, echoRight);
  delay(50);

  Serial.print("Front: ");
  Serial.print(front);
  Serial.print(" cm  Left: ");
  Serial.print(left);
  Serial.print(" cm  Right: ");
  Serial.print(right);
  Serial.print(" cm");

  // IMU read and print
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);  
  Wire.endTransmission(false);
  Wire.requestFrom(MPU,14,true);  
  AcX=Wire.read()<<8|Wire.read();    
  AcY=Wire.read()<<8|Wire.read();  
  AcZ=Wire.read()<<8|Wire.read(); 
  Tmp = Wire.read() << 8 | Wire.read(); 
  GyX=Wire.read()<<8|Wire.read();  
  GyY=Wire.read()<<8|Wire.read();  
  GyZ=Wire.read()<<8|Wire.read();  
  
  Serial.print("Acc: ");
  Serial.print("X = "); Serial.print(AcX);
  Serial.print(" | Y = "); Serial.print(AcY);
  Serial.print(" | Z = ");  Serial.print(AcZ); 
  
  Serial.print("Gyro: ");
  Serial.print("X  = "); Serial.print(GyX);
  Serial.print(" | Y = "); Serial.print(GyY);
  Serial.print(" | Z = "); Serial.println(GyZ);
  Serial.println(" ");
  delay(333);


}
