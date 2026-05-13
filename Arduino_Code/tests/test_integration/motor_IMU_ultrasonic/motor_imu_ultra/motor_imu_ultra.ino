#include "bsp_motor_iic.hpp"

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

long readUltrasonicRaw(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  return duration;  // raw microseconds
}

void setup() {
  // Declare I/O for ultrasonics
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);

  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);

  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  

  // IMU
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);  
  Wire.write(0);    
  Wire.endTransmission(true);

  // Encoder-Motor setup
  Serial.begin(115200);
  IIC_Motor_Init();
  Serial.begin(115200);

}

void loop() {
  // 1. Read Sensor Data

  // Ultrasonic Sensors
  // Small delay to prevent cross talk
  long front = readUltrasonicRaw(trigFront, echoFront);
  delayMicroseconds(2000);
  long left = readUltrasonicRaw(trigLeft, echoLeft);
  delayMicroseconds(2000);
  long right = readUltrasonicRaw(trigRight, echoRight);
  delayMicroseconds(2000);

  // IMU 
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
  
  // Encoders
  Read_ALL_Enconder();

  int m1 = Encoder_Now[0];
  int m2 = Encoder_Now[1];
  int m3 = Encoder_Now[2];
  int m4 = Encoder_Now[3];

  // 2. Print Sensor Data as CSV 
  // US,F,L,R,IMU,ACCX,ACCY,ACCZ,GYX,GYY,GYZ,ENC,M1,M2,M3,M4
  Serial.print("US,");
  Serial.print(front); Serial.print(",");
  Serial.print(left);  Serial.print(",");
  Serial.print(right); Serial.print(",");

  Serial.print("IMU,");
  Serial.print(AcX); Serial.print(",");
  Serial.print(AcY); Serial.print(",");
  Serial.print(AcZ); Serial.print(",");
  Serial.print(GyX); Serial.print(",");
  Serial.print(GyY); Serial.print(",");
  Serial.print(GyZ); Serial.print(",");

  Serial.print("ENC,");
  Serial.print(m1); Serial.print(",");
  Serial.print(m2); Serial.print(",");
  Serial.print(m3); Serial.print(",");
  Serial.print(m4);

  Serial.println();  // IMPORTANT: frame delimiter

  // =========================
  // 3. TIMING CONTROL
  // =========================

  delay(50);  // controls overall sampling rate


}
