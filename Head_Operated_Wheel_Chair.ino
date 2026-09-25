#include <Arduino.h>
#include <Wire.h>
#include <TinyMPU6050.h>

// ====== MPU6050 Setup ======
MPU6050 mpu(Wire);
float gx, gy, gz;   // Gyro readings (deg/sec)
float angleX = 0, angleY = 0, angleZ = 0; // Integrated angles
unsigned long prevTime;

// ====== Motor Driver Pins (BTS7960) ======
// Motor 1 (Left)
#define L_RPWM 3
#define L_LPWM 9
// Motor 2 (Right)
#define R_RPWM 5
#define R_LPWM 6

// ====== Movement Settings ======
int motorSpeed = 150; // PWM value (0–255)
int threshold = 30;   // Tilt angle threshold in degrees

// ====== Functions ======
void stopMotors() {
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, 0);
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, 0);
}

void moveForward() {
  analogWrite(L_RPWM, motorSpeed);
  analogWrite(L_LPWM, 0);
  analogWrite(R_RPWM, motorSpeed);
  analogWrite(R_LPWM, 0);
}

void moveBackward() {
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, motorSpeed);
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, motorSpeed);
}

void turnLeft() {
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, motorSpeed);
  analogWrite(R_RPWM, motorSpeed);
  analogWrite(R_LPWM, 0);
}

void turnRight() {
  analogWrite(L_RPWM, motorSpeed);
  analogWrite(L_LPWM, 0);
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, motorSpeed);
}

// ====== Setup ======
void setup() {
  Serial.begin(115200);
  Wire.begin();

  pinMode(L_RPWM, OUTPUT);
  pinMode(L_LPWM, OUTPUT);
  pinMode(R_RPWM, OUTPUT);
  pinMode(R_LPWM, OUTPUT);

  Serial.println("Initializing MPU6050...");
  mpu.Initialize();
  Serial.println("Calibrating MPU6050...");
  mpu.Calibrate();
  Serial.println("Calibration complete!");

  prevTime = millis();
}

// ====== Main Loop ======
void loop() {
  unsigned long currTime = millis();
  float dt = (currTime - prevTime) / 1000.0; // seconds
  prevTime = currTime;

  mpu.Execute();

  gx = mpu.GetGyroX();
  gy = mpu.GetGyroY();
  gz = mpu.GetGyroZ();

  // Integrate gyro values into angles
  angleX += gx * dt;
  angleY += gy * dt;
  angleZ += gz * dt;

  Serial.print("AngleX: "); Serial.print(angleX);
  Serial.print("\tAngleY: "); Serial.print(angleY);
  Serial.print("\tAngleZ: "); Serial.println(angleZ);

  // Movement logic based on integrated angles
  if (angleX > threshold) {
    moveForward();
  }
  else if (angleX < -threshold) {
    moveBackward();
  }
  else if (angleY > threshold) {
    turnRight();
  }
  else if (angleY < -threshold) {
    turnLeft();
  }
  else {
    stopMotors();
  }

  delay(50);
}