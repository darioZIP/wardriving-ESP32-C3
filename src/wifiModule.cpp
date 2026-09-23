#include <Arduino.h>
#include "wifiModule.h"

namespace wifiModule { 

void init() {
    WiFi.mode(WIFI_STA);
}

void insideWifi() {
    Serial.println("Hello from insideWifi() function");
}

// Scans WiFi Networks. Save results in an array
void scan() {
    // Will scan for all available networks found, and save their info in an array (?)
    // WiFi.scanNetworks will return the number of networks found
  int n = WiFi.scanNetworks();
  Serial.println("scan done");
  if (n == 0) {
      Serial.println("no networks found");
  } else {
    Serial.print(n);
    Serial.println(" networks found");
    for (int i = 0; i < n; ++i) {
      // Print SSID and RSSI for each network found
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN)?" ":"*");
      delay(10);
    }
  }
  Serial.println("");
}




}




