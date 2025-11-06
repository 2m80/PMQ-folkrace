#include "Bluetooth.h"
#include <Arduino.h>
#include "Config.h"

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

void ServerCallbacks::onConnect(BLEServer* pServer) {
    btInstance->deviceConnected = true;
    Serial.println("Device connected");
    btInstance->btControllerEnabled = true;
}

void ServerCallbacks::onDisconnect(BLEServer* pServer) {
    btInstance->deviceConnected = false;
    Serial.println("Device disconnected");
    btInstance->advertise();
}

void Callbacks::onWrite(BLECharacteristic* pCharacteristic) {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
        btInstance->handleRx(value);
    }
}

void Bluetooth::advertise() {
    if (pServer) {
        pServer->getAdvertising()->start();
        Serial.println("BLE ready, waiting for connection...");
    }
}

void Bluetooth::setup() {
    BLEDevice::init("PMQ");

    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new ServerCallbacks(this));

    BLEService* pService = pServer->createService(SERVICE_UUID);

    pTxCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID_TX,
        BLECharacteristic::PROPERTY_NOTIFY
    );
    pTxCharacteristic->addDescriptor(new BLE2902());

    BLECharacteristic* pRxCharacteristic = pService->createCharacteristic(
        CHARACTERISTIC_UUID_RX,
        BLECharacteristic::PROPERTY_WRITE
    );
    pRxCharacteristic->setCallbacks(new Callbacks(this));

    pService->start();
    advertise();
}

void Bluetooth::notify(const String& message) {
    if (pTxCharacteristic != nullptr) {
        pTxCharacteristic->setValue(message);
        pTxCharacteristic->notify();
    }
}

void Bluetooth::sendChart(const String labels[], const float values[], int count) {
    String msg;
    for (int i = 0; i < count; i++) {
        msg += labels[i] + ":" + String(values[i], 2);
        if (i < count - 1) msg += ",";
    }
    notify(msg);
}

void Bluetooth::sendMessage(const String& msg) {
    notify("MSG " + msg);
}

void Bluetooth::handleRx(const String& msg) {
    int firstSpace = msg.indexOf(' ');
    String command = msg;
    String args = "";

    if (firstSpace != -1) {
        command = msg.substring(0, firstSpace);
        args = msg.substring(firstSpace + 1);
    }

    float value = 0.0;
    if (command == "setMove") {
        sscanf(args.c_str(), "%f %f", &x, &y);
    } else if (command == "control") {
        btControllerEnabled = !btControllerEnabled;
        sendMessage("Controlled state: " + String(btControllerEnabled));
        Serial.println("Controller state changed");
    } else if (command == "p") {
        sendMessage("changed kP Value to " + args);

        sscanf(args.c_str(), "%f", &value);
        steeringPID.pCal(value);
        steeringPID.resetIntegral();
    } else if (command == "i") {
        sendMessage("changed kI value to " + args);

        sscanf(args.c_str(), "%f", &value);
        steeringPID.pCal(value);
        steeringPID.resetIntegral();
    } else if (command == "d") {
        sendMessage("changed kD value to " + args);

        sscanf(args.c_str(), "%f", &value);
        steeringPID.pCal(value);
        steeringPID.resetIntegral();
    } else if (command == "c") {
        sendMessage("changed integralClamp value to " + args);

        sscanf(args.c_str(), "%f", &value);
        steeringPID.pCal(value);
        steeringPID.resetIntegral();
    } else {
        sendMessage("Unknown command :P");
        sendMessage(" \"control\" - Toggle control mode");
        sendMessage(" \"setMove (float)x (float)y\" - Manually set movement speed in control mode");
        sendMessage(" \"p (float)kP \" - change kP of angle error PID");
        sendMessage(" \"i (float)kI \" - change kI of angle error PID");
        sendMessage(" \"d (float)kD \" - change kD of angle error PID");
        sendMessage(" \"c (float)integralClamp \" - change integral clamp of angle error PID");
    }
}







