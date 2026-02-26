#include <Arduino.h>
#include <WiFi.h>
 
#if ESP_IDF_VERSION_MAJOR >= 5
    #include <esp_eap_client.h>
#else
    #include "esp_wpa2.h" //Nur bei Schulnetz notwendig
#endif
 
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include "credentials.h"
 
AsyncWebServer server(80);
 
void setupWiFi() {
    WiFi.mode(WIFI_STA);
    Serial.print("Verbinde mit SSID: ");
    Serial.println(WIFI_SSID);
    
    // Normale WiFi-Verbindung (für Hotspot/normales Netzwerk)
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    WiFi.setHostname("myESPdevice"); //set Hostname for your device
    
    int attempts = 0;
    while (WiFi.waitForConnectResult() != WL_CONNECTED) {
        attempts++;
        Serial.print("Connection attempt ");
        Serial.print(attempts);
        Serial.println(" failed!");
        delay(2000);
        
        if (attempts >= 10) {
            Serial.println("Konnte nicht verbinden. Neustart...");
            ESP.restart();
        }
    }
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP()); //print LAN IP  
}
 
void setFileSystem() {
    if (!LittleFS.begin(true)) {
        Serial.println("An Error has occurred while mounting LittleFS");
        return;
    }
    Serial.println("LittleFS mounted successfully");
}

void setupWebServer() {
    server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
    server.on("/hello", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(200, "text/plain", "Hello, World!");
    });
 
    // Start server
    server.begin();
}

void setup()
{
  Serial.begin(115200);
    //Init Hardware

    //Init Software

    //Setup WiFi
    setupWiFi();
    //Init Filesystem
    setFileSystem();
    //Init Webserver
    setupWebServer();
}
 
void loop()
{
  vTaskDelay(pdMS_TO_TICKS(1000));
}