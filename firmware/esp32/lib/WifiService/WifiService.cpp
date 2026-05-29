#include "WifiService.h"
#include <WiFi.h>
#include "WifiConfig.h"

WifiService::WifiService(WifiStorageService* storageService)
{
    storage = storageService;
}

void WifiService::begin()
{
    storage->begin();

    if (storage->hasCredentials())
    {
        connectToSavedWifi();

        if (isConnected())
            return;
    }

    startAccessPoint();
}

void WifiService::connectToSavedWifi()
{
    String ssid = storage->getSsid();
    String password = storage->getPassword();

    Serial.println();
    Serial.print("Conectando ao Wi-Fi salvo: ");
    Serial.println(ssid);

    WiFi.mode(WIFI_STA);
    WiFi.setHostname(WIFI_HOSTNAME);
    WiFi.begin(ssid.c_str(), password.c_str());

    unsigned long startAttemptTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttemptTime < WIFI_CONNECT_TIMEOUT_MS)
    {
        Serial.print(".");
        delay(500);
    }

    Serial.println();

    if (isConnected())
    {
        accessPointMode = false;
        Serial.println("Wi-Fi conectado.");
        printConnectionInfo();
    }
    else
    {
        Serial.println("Falha ao conectar no Wi-Fi salvo.");
    }
}

void WifiService::startAccessPoint()
{
    accessPointMode = true;

    WiFi.mode(WIFI_AP);
    WiFi.softAP("MaquinaFilamentoPet-Setup");

    Serial.println("Modo configuracao iniciado.");
    Serial.print("Rede: ");
    Serial.println("MaquinaFilamentoPet-Setup");
    Serial.print("IP: ");
    Serial.println(WiFi.softAPIP());
}

bool WifiService::isConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

bool WifiService::isAccessPointMode()
{
    return accessPointMode;
}

String WifiService::getIpAddress()
{
    if (accessPointMode)
        return WiFi.softAPIP().toString();

    if (!isConnected())
        return "0.0.0.0";

    return WiFi.localIP().toString();
}

String WifiService::getMacAddress()
{
    return WiFi.macAddress();
}

int WifiService::getSignalStrength()
{
    if (!isConnected())
        return 0;

    return WiFi.RSSI();
}

void WifiService::printConnectionInfo()
{
    Serial.print("IP: ");
    Serial.println(getIpAddress());

    Serial.print("MAC: ");
    Serial.println(getMacAddress());

    Serial.print("RSSI: ");
    Serial.println(getSignalStrength());
}