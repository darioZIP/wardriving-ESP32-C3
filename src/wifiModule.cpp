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
  wifiCount = WiFi.scanNetworks(true);
  
}
  void show() {
    wifiCount = WiFi.scanComplete(); // checks if the scan is complete or not. Puts value in wifiCount
    Serial.print("wifi status: ");
    Serial.print(wifiCount);
    if (wifiCount == -1) {
    Serial.println("WiFi scan in progress...");
  }
  if (wifiCount >= 0) {
    Serial.print(wifiCount);
    Serial.println(" networks found");
    
    for (int i = 0; i < wifiCount; ++i) {
      // Print SSID and RSSI for each network found
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println(WiFi.encryptionType(i));
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN)?" ":"*");
    }
  Serial.println("Done printing. Deleting results from memory.");
  WiFi.scanDelete(); // Once current scan is done, delete results from memory.
  }
  Serial.println("");
  }

}




