#include "bsp_motor_iic.hpp"

unsigned long t1 = 0;
unsigned long t2 = 0;

void setup() {
  Serial.begin(115200);

  IIC_Motor_Init();
  delay(500);

  Set_motor_type(3);   // important: working mode
  delay(200);

  Serial.println("START");
}

void loop() {

  // --- motor command (10–20 Hz) ---
  if (millis() - t1 > 50) {
    control_speed(200,200,200,200);
    t1 = millis();
  }

  // --- encoder read (5–10 Hz) ---
  if (millis() - t2 > 100) {

    Read_ALL_Enconder();

    Serial.print("M1:");
    Serial.print(Encoder_Now[0]);

    Serial.print(" M2:");
    Serial.print(Encoder_Now[1]);

    Serial.print(" M3:");
    Serial.print(Encoder_Now[2]);

    Serial.print(" M4:");
    Serial.println(Encoder_Now[3]);

    t2 = millis();
  }
}