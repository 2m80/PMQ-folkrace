#include <Arduino.h>
#include "PID.h"

float PID::tick (float target, float value, float deltaTime) {
  if (deltaTime <= 0.00f) {
    return lastOutput;
  }

  float error = target - value;
  integral = constrain(integral + error * deltaTime, -integralClamp, integralClamp);

  float derivative = (error - previousError) / deltaTime; // you really need to smoothe out the motor encoder reading
  // For example if the noise is even 1 the result of this will be 100 before the coefficient is applied
  previousError = error;
  float output = p * error + i * integral + d * derivative;
  lastOutput = output;
  return output;
}

void PID::resetIntegral() {
  integral = 0;
}

void PID::pCal(float p_) {
  p=p_;
}

void PID::iCal(float i_) {
  i=i_;
}

void PID::dCal(float d_) {
  d=d_;
}