#include "bsp_motor_iic.hpp"

void setup() {
  Serial.begin(115200);
  IIC_Motor_Init();
  Set_motor_type(3);
  delay(200);
}

void loop() {
  Read_ALL_Enconder();

  Serial.print(Encoder_Now[0]); Serial.print(" ");
  Serial.print(Encoder_Now[1]); Serial.print(" ");
  Serial.print(Encoder_Now[2]); Serial.print(" ");
  Serial.println(Encoder_Now[3]);

  delay(200);
}