//Chatgpt aitas

#pragma once
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Arduino.h>


class Bluetooth; // forward declaration

class ServerCallbacks : public BLEServerCallbacks {
public:
    ServerCallbacks(Bluetooth* bt) : btInstance(bt) {}
    void onConnect(BLEServer* pServer) override;
    void onDisconnect(BLEServer* pServer) override;

private:
    Bluetooth* btInstance;
};

class Callbacks : public BLECharacteristicCallbacks {
public:
    Callbacks(Bluetooth* bt) : btInstance(bt) {}
    void onWrite(BLECharacteristic* pCharacteristic) override;

private:
    Bluetooth* btInstance;
};

class Bluetooth {
public:
    void setup();
    void notify(const String& message);
    void handleRx(const String& msg);

    void sendChart(const String labels[], const float values[], int count);
    void sendMessage(const String& msg);
    
    bool deviceConnected = false;
    bool btControllerEnabled = false;

    float y = 0.0f;
    float x = 0.0f;

    void advertise();
private:
    BLEServer* pServer = nullptr;
    BLECharacteristic* pTxCharacteristic = nullptr;
    
};
