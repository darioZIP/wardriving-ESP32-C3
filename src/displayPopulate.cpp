#include <Arduino.h>
#include "displayPopulate.h"
// Specifies pixel size of map (MUST be a square)
struct {
    int mapSize = 40;
    String position = "bottom-left";
} mapSettings;

// Used to draw map on scene 1.
void drawMap(double &latitude, double &altitude) {
    
    // TODO - Implementation
    //switch (mapSettings.position) {}
    
}

void screenDisplay()
{
    display.clear(); // Clears display buffer. For now forces full clean.
    switch (currentScreen)
    {
    case 1:
        Serial.println("Inside case 1.");
        // Display time
        display.setTextAlignment(TEXT_ALIGN_LEFT);
        display.setFont(ArialMT_Plain_10);
        display.drawString(0, 0, "Time: " + String(counter.min) + ":" + String(counter.sec));
        // TODO Display battery percentage
        

        // Render depending on which features are enabled.
        if (feature.screen1.lgt == true)
        {
            //Serial.println("Rendering longitude");
            display.drawString(0,10,""+String(position.longitude,5));
            
        }
        if (feature.screen1.lat == true) {
            //Serial.println("Rendering latitude");
            display.drawString(calculateWidth(position.latitude),10,""+String(position.latitude,5));
        }

        if (feature.screen1.alt == true) {
            //Serial.println("Rendering altitude");
            display.drawString(0,20, "" + String(position.altitude,5));
        }

        if (feature.screen1.map == true) {
            Serial.println("Rendering map");
            // Map needs to be rendered (lol good luck fucker)
            drawMap(position.latitude, position.altitude);
        }
        Serial.println("Buffer rendering: done");
display.display(); // Pushes video buffer into display
        break;
    case 0:
        Serial.println("Inside menu");
        break;
    }
}