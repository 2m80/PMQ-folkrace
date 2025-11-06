#ifndef SENSORCONTROL_H
#define SENSORCONTROL_H

#include <VL53L1X.h>

struct Sensor {
  int xshutPin;
  int i2cAddress;
  int index;
};

class SensorControl {
public:
  SensorControl(Sensor left, Sensor mid, Sensor right);

  bool begin();
  int readSensorData(int index);
  static constexpr int TIMEOUT_VALUE = 0xFFFF;

private:
  unsigned long lastReadTime = 0;
  bool initOne(Sensor& sensor);
  Sensor sensor_[3];
  VL53L1X devs_[3];

  int lastValues_[3] = {TIMEOUT_VALUE, TIMEOUT_VALUE, TIMEOUT_VALUE};
};
#endif