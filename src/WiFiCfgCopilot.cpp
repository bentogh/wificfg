#include "WiFiCfgCopilot.h"
#include "captive_portal.h"

Preferences prefs;
WiFiCfgCopilot::WiFiCfgCopilot() : server(80) {}

void WiFiCfgCopilot::begin() {
    WiFi.disconnect(); // Ensure clean start
    prefs.begin("wifi", true); // open in read only
    _ssid = prefs.getString("ssid");
    _password = prefs.getString("pass");
    prefs.end();
    Serial.println("Information from Preferences is loaded.");
}

void WiFiCfgCopilot::loop() {
    server.handleClient();// handle HTTP requests
    dns.processNextRequest(); // Handle DNS redirection
}

void WiFiCfgCopilot::connect() {
    WiFi.begin(_ssid, _password);
    sprintf(buffer,"Connecting to AP %s:%s",_ssid, _password);
    Serial.println(buffer);
}

void WiFiCfgCopilot::disconnect() {
    WiFi.disconnect();
    sprintf(buffer,"Disconnecting from %s",_ssid);
    Serial.println(buffer);
}

void WiFiCfgCopilot::startCaptivePortal(const char* apName, const char* apPassword) {
    _apName = apName;
    _apPass = apPassword;
    WiFi.disconnect();
    delay (100); //let the AP settle
    WiFi.mode(WIFI_MODE_AP);
    bool success = WiFi.softAP(apName,apPassword);
    Serial.println(success ? "AP started" : "AP failed");
    delay (100); // let AP settle
    Serial.println("AP IP: " + WiFi.softAPIP().toString()); // print IP if 0.0.0.0 AP didn't init correctly
    IPAddress apIP = WiFi.softAPIP();
    success = dns.start(DNS_PORT, "*", WiFi.softAPIP()); // redirect all domains to AP IP
    Serial.println(success ? "DNS started" : "DNS failed");
    Serial.println("DNS redirecting to: " + apIP.toString());

    server.on("/", [this]() {
        String html = WIFI_CFG_PORTAL_HTML;
        html.replace("{saved_ssid}", _ssid);
        html.replace("{saved_pass}", _password);
        server.send(200, "text/html", html);
    }); // handle root
    server.on("/submitwf", HTTP_POST, [this]() {handleSubmitWf();});
    server.on("/reset", HTTP_POST, [this]() {handleReset();});
    server.on("/generate_204", [this]() { server.send(204, "text/plain", ""); }); // android
    server.on("/hotspot-detect.html", [this]() { server.send(200, "text/html", "<HTML><BODY>Success</BODY></HTML>"); }); // ios
    server.on("/connecttest.txt", [this]() { server.send(200, "text/plain", "Microsoft Connect Test"); }); // windows
    server.onNotFound([this]() { server.sendHeader("Location", "/", true); server.send(302, "text/plain", "");});
    server.begin();
    sprintf(buffer,"Captive portal created @ %s:%s",_apName,_apPass);
    Serial.println(buffer);
}


void WiFiCfgCopilot::handleSubmitWf() {
  _ssid = server.arg("ssid");
  _password = server.arg("password");

  prefs.begin("wifi", false);
  prefs.putString("ssid", _ssid);
  prefs.putString("pass", _password);
  prefs.end();
  
  sprintf(buffer,"Credential %s:%s saved.",_ssid,_password);
  Serial.println(buffer);
  server.sendHeader("Location", "/");
  server.send(303); //Redirect to root
}

void WiFiCfgCopilot::handleReset() {
    server.send(200, "text/html","<h2>Restarting device...</h2>");
    delay(500);
    ESP.restart();
}
