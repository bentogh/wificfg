#pragma once
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <DNSServer.h>

class WiFiCfgCopilot {
public:
    WiFiCfgCopilot();
    void begin();
    void loop(); // Non-blocking connect logic
    void connect();
    void disconnect();
    void startCaptivePortal(const char* apName, const char* apPassword);

private:
    void handleSubmitWf();
    void handleReset();

    char buffer[50];
    WebServer server;
    DNSServer dns;
    const byte DNS_PORT = 53;
    String _ssid;
    String _password;
    String _apName;
    String _apPass;
};