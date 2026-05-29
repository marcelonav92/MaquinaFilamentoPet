#include "WifiStorageService.h"

void WifiStorageService::begin()
{
    preferences.begin("wifi", false);
}

void WifiStorageService::saveCredentials(const String& ssid, const String& password)
{
    preferences.putString("ssid", ssid);
    preferences.putString("password", password);
}

String WifiStorageService::getSsid()
{
    return preferences.getString("ssid", "");
}

String WifiStorageService::getPassword()
{
    return preferences.getString("password", "");
}

bool WifiStorageService::hasCredentials()
{
    return getSsid().length() > 0;
}

void WifiStorageService::clearCredentials()
{
    preferences.clear();
}