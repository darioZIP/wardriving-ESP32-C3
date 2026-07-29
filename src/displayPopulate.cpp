#include <Arduino.h>
#include "displayPopulate.h"


void testFunction1()
{
    Serial.println("Inside displayPopulate");
    if (feature.screen == true)
    {
        Serial.println("Screen is enabled.");
    }
}

void screenDisplay()
{
    display.clear(); // Clears display buffer. For now forces full clean.
    switch (currentScreen)
    {
    case 1:
        Serial.println("Inside screen 1.");
        // Display time
        display.setTextAlignment(TEXT_ALIGN_LEFT);
        display.setFont(ArialMT_Plain_10);
        display.drawString(0, 0, "Time: " + String(counter.min) + ":" + String(counter.sec));
        // Display battery percentage
        
        display.setTextAlignment(TEXT_ALIGN_LEFT);
        display.setFont(ArialMT_Plain_10);
        // Render depending on which features are enabled.
        if (feature.screen1.lgt == true)
        {
            Serial.println("Rendering longitude");
            display.drawString(0,10,""+String(position.longitude,5));
            
        }
        if (feature.screen1.lat == true) {
            Serial.println("Rendering latitude");
            display.drawString(calculateWidth(position.latitude),10,""+String(position.latitude,5));
        }

        if (feature.screen1.alt == true) {
            Serial.println("Rendering altitude");
            display.drawString(0,20, "" + String(position.altitude,5));
        }

        if (feature.screen1.map == true) {
            Serial.println("Rendering map");
            // Map needs to be rendered (lol good luck fucker)
        }
        Serial.println("Display print: done");
display.display(); // Pushes video buffer into display
        break;
    case 0:
        Serial.println("Inside menu");
        break;
    }
}