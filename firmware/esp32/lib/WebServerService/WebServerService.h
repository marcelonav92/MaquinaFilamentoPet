#ifndef WEB_SERVER_SERVICE_H
#define WEB_SERVER_SERVICE_H

#include <Arduino.h>
#include <WebServer.h>
#include "WifiService.h"
#include "WifiStorageService.h"

class WebServerService
{
public:
    WebServerService(WifiService* wifiService, WifiStorageService* storageService);

    void begin();
    void handleClient();

private:
    WebServer server;
    WifiService* wifi;
    WifiStorageService* storage;

    void configureRoutes();

    void handleRoot();
    void handleWifiStatus();
    void handleWifiConfig();
    void handleWifiReset();
    void handleNotFound();

    void sendJson(int statusCode, const String& json);
};

#endif