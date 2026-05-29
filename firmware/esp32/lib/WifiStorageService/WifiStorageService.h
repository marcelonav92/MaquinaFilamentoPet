#ifndef WIFI_STORAGE_SERVICE_H
#define WIFI_STORAGE_SERVICE_H

#include <Arduino.h>
#include <Preferences.h>

class WifiStorageService
{
public:
    void begin();

    void saveCredentials(const String& ssid, const String& password);
    String getSsid();
    String getPassword();

    bool hasCredentials();
    void clearCredentials();

private:
    Preferences preferences;
};

#endif