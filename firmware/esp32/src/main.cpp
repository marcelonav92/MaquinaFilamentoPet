#include <Arduino.h>
#include <WifiStorageService.h>
#include <WifiService.h>
#include <WebServerService.h>

WifiStorageService wifiStorageService;
WifiService wifiService(&wifiStorageService);
WebServerService webServerService(&wifiService, &wifiStorageService);

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println("Iniciando MaquinaFilamentoPet...");

    wifiService.begin();
    webServerService.begin();
}

void loop()
{
    webServerService.handleClient();
    delay(10);
}