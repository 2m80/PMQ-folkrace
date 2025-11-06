#pragma once
#include "PID.h"

class MotorControl {
public: 
  static void begin(float p_, float i_, float d_, float clamp_);
  static void moveStraight(int pwm);
  static void turn(int leftSpeed, int rightSpeed);
  static void moveRaw(int leftSpeed, int rightSpeed);
  static void stop();

  static void setTarget(float leftSpeed, float rightSpeed);
  static void tick(float deltaTime);
private:
  static void right(int pwm);
  static void left(int pwm);
  static void rightCountISR();
  static void leftCountISR();
  static volatile int leftCount, rightCount;
  static float leftTarget, rightTarget;
  static float leftActual, rightActual;
  static PID leftMotorPID;
  static PID rightMotorPID;
};