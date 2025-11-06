#ifndef CONFIG_H
#define CONFIG_H

#define LEFT_MOTOR_PWM 23
#define LEFT_MOTOR_DIR1 22
#define LEFT_MOTOR_DIR2 21

#define RIGHT_MOTOR_PWM 18
#define RIGHT_MOTOR_DIR1 19
#define RIGHT_MOTOR_DIR2 20

#define RIGHT_MOTOR_HALL_A 1
#define RIGHT_MOTOR_HALL_B 3

#define LEFT_MOTOR_HALL_A 13
#define LEFT_MOTOR_HALL_B 12

#define I2C_SDA 6
#define I2C_SCL 7

#include "PID.h"
extern PID steeringPID; //dont ask

#endif
