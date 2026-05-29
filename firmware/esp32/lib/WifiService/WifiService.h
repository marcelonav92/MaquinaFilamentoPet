#ifndef WIFI_SERVICE_H
#define WIFI_SERVICE_H

#include <Arduino.h>
#include "WifiStorageService.h"

class WifiService
{
public:
    WifiService(WifiStorageService* storageService);

    void begin();
    void startAccessPoint();

    bool isConnected();
    bool isAccessPointMode();

    String getIpAddress();
    String getMacAddress();
    int getSignalStrength();

private:
    WifiStorageService* storage;
    bool accessPointMode = false;

    void connectToSavedWifi();
    void printConnectionInfo();
};

#endif