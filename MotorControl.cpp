#include <Encoder.h>
#include <Arduino.h>
#include "MotorControl.h"
#include "Config.h"

PID MotorControl::leftMotorPID(0, 0, 0, 0);
PID MotorControl::rightMotorPID(0, 0, 0, 0);

Encoder leftMotorEncoder(LEFT_MOTOR_HALL_A,LEFT_MOTOR_HALL_B);
Encoder rightMotorEncoder(RIGHT_MOTOR_HALL_A,RIGHT_MOTOR_HALL_B);

float MotorControl::leftActual = 0;
float MotorControl::rightActual = 0;
float MotorControl::leftTarget = 0;
float MotorControl::rightTarget = 0;
long rightLast = 0;
long leftLast = 0;

void MotorControl::begin(float p_, float i_, float d_, float clamp_) {
  leftMotorPID = PID(p_,i_,d_,clamp_);
  rightMotorPID = PID(p_,i_,d_,clamp_);

  leftActual = 0;
  rightActual = 0;

  leftTarget = 0;
  rightTarget = 0;


  pinMode(LEFT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_DIR1, OUTPUT);
  pinMode(LEFT_MOTOR_DIR2, OUTPUT);
  
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(RIGHT_MOTOR_DIR1, OUTPUT);
  pinMode(RIGHT_MOTOR_DIR2, OUTPUT);
}

void MotorControl::stop() {
  analogWrite(LEFT_MOTOR_PWM, 0);
  analogWrite(RIGHT_MOTOR_PWM, 0);
}

void MotorControl::moveStraight(int pwm) {
  left(pwm);
  right(pwm);
}

void MotorControl::turn(int leftSpeed, int rightSpeed) {
  moveRaw(leftSpeed, rightSpeed);
}

void MotorControl::moveRaw(int leftSpeed, int rightSpeed) {
  left(leftSpeed);
  right(rightSpeed);
}

void MotorControl::setTarget(float leftSpeed, float rightSpeed) {
  leftTarget = leftSpeed;
  rightTarget = rightSpeed;
}

void MotorControl::tick(float deltaTime) {

  if ( deltaTime <= 0 ) { return; }
  int leftClicks = leftMotorEncoder.read() - leftLast;
  int rightClicks = -(rightMotorEncoder.read() - rightLast);
  leftLast = leftMotorEncoder.read();
  rightLast = rightMotorEncoder.read();

  float leftRevs = (float)leftClicks/(7*35*4); // 7 clicks per rotation, 35:1 gear ratio and encoder library "4x counting mode" :clueless:
  float rightRevs = (float)rightClicks/(7*35*4);

  leftActual = leftRevs * (5 * 3.14) / deltaTime;
  rightActual = rightRevs * (5*3.14) / deltaTime;



  //float leftSend = leftMotorPID.tick(leftTarget, leftActual, deltaTime);
  //float rightSend = rightMotorPID.tick(rightTarget, rightActual, deltaTime);


  moveRaw( //Fuck motor PIDs rn, let it rawdog
    //constrain(leftTarget + leftSend,-255,255),
    //constrain(rightTarget + rightSend,-255,255)
    leftTarget,
    rightTarget
  );

}

// Private
void MotorControl::left(int pwm) { // -255 - 255 / Positiivsed sõidavad ette, negatiivsed taha
  digitalWrite(LEFT_MOTOR_DIR1, (pwm >= 0) ? LOW : HIGH);
  digitalWrite(LEFT_MOTOR_DIR2, (pwm >= 0) ? HIGH : LOW);

  pwm = abs(pwm);
  analogWrite(LEFT_MOTOR_PWM, pwm);

}

void MotorControl::right(int pwm) {
  digitalWrite(RIGHT_MOTOR_DIR1, (pwm >= 0) ? LOW : HIGH);
  digitalWrite(RIGHT_MOTOR_DIR2, (pwm >= 0) ? HIGH : LOW);

  pwm = abs(pwm);
  analogWrite(RIGHT_MOTOR_PWM, pwm);
}

