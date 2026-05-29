#include "WebServerService.h"
#include <ArduinoJson.h>
#include <WiFi.h>

WebServerService::WebServerService(WifiService* wifiService, WifiStorageService* storageService)
    : server(80)
{
    wifi = wifiService;
    storage = storageService;
}

void WebServerService::begin()
{
    configureRoutes();
    server.begin();

    Serial.println("WebServer iniciado.");
    Serial.print("URL: http://");
    Serial.println(wifi->getIpAddress());
}

void WebServerService::handleClient()
{
    server.handleClient();
}

void WebServerService::configureRoutes()
{
    server.on("/", HTTP_GET, [this]() {
        handleRoot();
    });

    server.on("/wifi/status", HTTP_GET, [this]() {
        handleWifiStatus();
    });

    server.on("/wifi/config", HTTP_POST, [this]() {
        handleWifiConfig();
    });

    server.on("/wifi/reset", HTTP_POST, [this]() {
        handleWifiReset();
    });

    server.onNotFound([this]() {
        handleNotFound();
    });
}

void WebServerService::handleRoot()
{
    sendJson(200, "{\"app\":\"MaquinaFilamentoPet\",\"status\":\"online\"}");
}

void WebServerService::handleWifiStatus()
{
    String json = "{";
    json += "\"connected\":" + String(wifi->isConnected() ? "true" : "false") + ",";
    json += "\"accessPointMode\":" + String(wifi->isAccessPointMode() ? "true" : "false") + ",";
    json += "\"ip\":\"" + wifi->getIpAddress() + "\",";
    json += "\"rssi\":" + String(wifi->getSignalStrength());
    json += "}";

    sendJson(200, json);
}

void WebServerService::handleWifiConfig()
{
    String body = server.arg("plain");

    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, body);

    if (error)
    {
        sendJson(400, "{\"error\":\"JSON invalido\"}");
        return;
    }

    String ssid = doc["ssid"] | "";
    String password = doc["password"] | "";

    if (ssid.length() == 0)
    {
        sendJson(400, "{\"error\":\"SSID obrigatorio\"}");
        return;
    }

    storage->saveCredentials(ssid, password);

    sendJson(200, "{\"success\":true,\"message\":\"Wi-Fi salvo. Reiniciando...\"}");

    delay(1000);
    ESP.restart();
}

void WebServerService::handleWifiReset()
{
    storage->clearCredentials();

    sendJson(200, "{\"success\":true,\"message\":\"Credenciais removidas. Reiniciando...\"}");

    delay(1000);
    ESP.restart();
}

void WebServerService::handleNotFound()
{
    String json = "{";
    json += "\"error\":\"Rota nao encontrada\",";
    json += "\"path\":\"" + server.uri() + "\"";
    json += "}";

    sendJson(404, json);
}

void WebServerService::sendJson(int statusCode, const String& json)
{
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

    server.send(statusCode, "application/json", json);
}