#include <Arduino.h>
#include <Wire.h>
#include "SensorControl.h"
#include "Config.h"


SensorControl::SensorControl(Sensor left,Sensor mid,Sensor right) {
  sensor_[0] = left;
  sensor_[1] = mid;
  sensor_[2] = right;

  for(Sensor sensor : sensor_) {
    pinMode(sensor.xshutPin, OUTPUT);
    digitalWrite(sensor.xshutPin, LOW);
  };
  for (int i=0;i<3;i++) lastValues_[i] = TIMEOUT_VALUE;
};

bool SensorControl::begin() {
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);

  for(Sensor& sensorForInit: sensor_) {
    if(!initOne(sensorForInit)){
      return false;
    };
  };

  return true;
};

bool SensorControl::initOne(Sensor& sensor) {
  pinMode(sensor.xshutPin, INPUT);
  delay(20);

  devs_[sensor.index].setTimeout(100);
  if(!devs_[sensor.index].init()) {
    Serial.print(F("Sensor init failed at sensor "));
    Serial.println(sensor.index);
    return false;
  };
  devs_[sensor.index].setAddress(sensor.i2cAddress);
  devs_[sensor.index].startContinuous(100);
  return true;
};

int SensorControl::readSensorData(int index) {  
  if (devs_[index].dataReady()) {
    int distance = devs_[index].read(false); 
    if(devs_[index].timeoutOccurred()) {
      lastValues_[index] = TIMEOUT_VALUE;
    } else {
      lastValues_[index] = distance;
    }
  }
  return lastValues_[index];
};







