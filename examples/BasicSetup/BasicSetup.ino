#include <WiFiCfgCopilot.h>
#include <Bounce2.h>

WiFiCfgCopilot wf;
Bounce buttonAP = Bounce();
Bounce buttonConnect = Bounce();
Bounce buttonDisconnect = Bounce();
bool buttonConnectStatus = 0;

void setup() {
    delay(1000); // wait for esp32c3 onboard serial
    Serial.begin(115200);
    wf.begin();
    buttonAP.attach (9, INPUT_PULLUP);
    buttonAP.interval (10);
    buttonConnect.attach (10, INPUT_PULLUP);
    buttonConnect.interval (10);
    buttonDisconnect.attach (20, INPUT_PULLUP);
    buttonDisconnect.interval (10);

}

void loop() {
    wf.loop();
    buttonAP.update();
    buttonConnect.update();
    buttonDisconnect.update();
    if (buttonAP.fell()){
        Serial.println("Button AP pressed");
        wf.startCaptivePortal("ESP32-C3", "Setup123");
    }
    if (buttonConnect.fell()){
        Serial.println("Button Connect pressed");
        buttonConnectStatus = !buttonConnectStatus;
        if (buttonConnectStatus){
            Serial.println("Try to connect...");
            wf.connect();
        } else {
            Serial.println("Try to disconnect...");
            wf.disconnect();
        }

    }
    if (buttonDisconnect.fell()){
        Serial.println("Button Print WiFi Status..");
        switch (WiFi.status()){
            case WL_IDLE_STATUS:
      Serial.println("WiFi idle...");
      break;

    case WL_NO_SSID_AVAIL:
      Serial.println("No SSID found.");
      break;

    case WL_SCAN_COMPLETED:
      Serial.println("Scan completed.");
      break;

    case WL_CONNECTED:
      Serial.println("Connected to WiFi!");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
      break;

    case WL_CONNECT_FAILED:
      Serial.println("Connection failed!");
      break;

    case WL_CONNECTION_LOST:
      Serial.println("Connection lost!");
      break;

    case WL_DISCONNECTED:
      Serial.println("WiFi disconnected.");
      break;

    default:
      Serial.println("Unknown status.");
      break; 
        }

    }
}