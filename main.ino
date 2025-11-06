#include <Arduino.h>
#include "Config.h"
#include "SensorControl.h"
#include "MotorControl.h"
#include "PID.h"
#include "Bluetooth.h"

Sensor left { .xshutPin = 2, .i2cAddress = 0x2A, .index = 0 };
Sensor mid { .xshutPin = 11, .i2cAddress = 0x2B, .index = 1 };
Sensor right { .xshutPin = 10, .i2cAddress = 0x2C, .index = 2 };
Bluetooth bt;
SensorControl sensors(left, mid, right);
PID steeringPID(1.0, 0, 0.02, 30.0);

float bluetoothX = 0;
float bluetoothY = 0;
float lastBluetoothY = 0;
long lastTime = 0;
float lastError = 0;

const int SIDE_SENSOR_TARGET = 1000; // Constrains
const int FRONT_SENSOR_TARGET = 120; // brake distance
const int MAX_BRAKE = 300; // Uhh maximum it will remove from.. read below Idk
const int FULL_BRAKE_DISTANCE = 50; // Distance from front sensor that the thingymajig stops applies MAX_BRAKE as brake
const int BASE_SPEED = 200; // base speed with no obstacles and turning
float KTURN = 120; // Turn coefficient, bigger turn coefficient sharper turns I guess
//const int LOOP_DELAY = 40; // Sensors arent this fast, might wanna slow it down cause the PID has the same input for multiple cycles. With it comes recalibration
const int LOOP_DELAY = 20;
const float ERROR_LP = 0.1f; // Angle lowpass filter
const float BT_FORWARD_LP = 0.9f; //Bluetooth WASD lowpass filter

void setup() {
  Serial.begin(115200);
  delay(2000);

  bt.setup();
  MotorControl::begin(1, 0.8, 0, 100000.0); 
  if (!sensors.begin()) { Serial.println(F("Sensor init fail")); while(true) { delay(100); } }
  
  delay(5000);
  MotorControl::stop();
  lastTime = millis();
}

void loop() {
  unsigned long now = millis();
  float deltaTime = (now - lastTime) / 1000.0f;
  if (now - lastTime < LOOP_DELAY) { return; }
  lastTime = now;

  // LARGE ISSUE!
  // Sensor comes loose and deltatime shoots up to like 200ms because of timeout :P
  // Maybe notify the bluetooth console when this happens AND decrease timeout in umm. wherever that was Idk
  int leftSensorDistance = constrain(sensors.readSensorData(left.index),0,SIDE_SENSOR_TARGET);
  int midSensorDistance = constrain(sensors.readSensorData(mid.index),0,FRONT_SENSOR_TARGET);
  int rightSensorDistance = constrain(sensors.readSensorData(right.index),0,SIDE_SENSOR_TARGET);

  //float error = (float)(rightSensorDistance - leftSensorDistance) * KTURN;
  float error = (float)(rightSensorDistance - leftSensorDistance) / (rightSensorDistance+leftSensorDistance+1) * KTURN;
  error = lastError * ERROR_LP + error * (1-ERROR_LP);
  lastError = error;

  float correction = steeringPID.tick(0,error,deltaTime);
  
  float brake = map(midSensorDistance, FULL_BRAKE_DISTANCE, FRONT_SENSOR_TARGET, MAX_BRAKE, 0);
  brake = constrain(brake, -MAX_BRAKE, MAX_BRAKE);

  float leftSend = BASE_SPEED - correction - brake;
  float rightSend = BASE_SPEED + correction - brake;

  if (bt.deviceConnected) {
    String names[] = {"deltaTime", "MAX", "0", "rSD", "mSD", "lSD"};
    float values[] = {deltaTime*1000.0f, 0.5, 0.0, rightSensorDistance, midSensorDistance, leftSensorDistance};
    int count = 6;
    bt.sendChart(names, values, count); 

    if (bt.btControllerEnabled) {
      bluetoothX = bt.x;
      bluetoothY = bt.y; 

      bluetoothY = lastBluetoothY * BT_FORWARD_LP + (1-BT_FORWARD_LP) * bluetoothY;
      lastBluetoothY = bluetoothY;

      leftSend = (bluetoothY*250 + bluetoothX*120);
      rightSend = (bluetoothY*250 - bluetoothX*120);
    }

    if (deltaTime*1000.0f > LOOP_DELAY*1.2) {
      bt.sendMessage("Loop is taking too long. Deltatime is " + String(deltaTime*1000.0f) + "ms");
    }
  }

  MotorControl::setTarget(
    constrain(leftSend,-255,255),
    constrain(rightSend,-255,255)
  );

  //if (now%2000 > 1000) { MotorControl::setTarget(50,50); } else { MotorControl::setTarget(50,50); }
  MotorControl::tick(deltaTime);
}
