// Libraries inclusion
#include <Arduino.h>
#include <Wire.h>
#include "SSD1306Wire.h"

// Initializing screen object 'display'
SSD1306Wire display(0x3c, SDA, SCL);

// INTERNAL CLOCK VARIABLES
unsigned long currentTime = 0; // Current time, fetched from millis() 
unsigned long previousTime[4] = {0}; // Previous time when action got executed.
int counter[3] = {0}; // HH:MM:SS

// BUTTON VARIABLES
struct Button {
  const uint8_t PIN;
  volatile uint32_t numberKeyPresses;
  volatile bool pressed;
};

Button button1 = {4, 0, false};
//variables to keep track of the timing of recent interrupts
volatile unsigned long button_time = 0;
volatile unsigned long last_button_time = 0;


// Functions here:
// function stored in IRAM (Faster than loading from cache)
void IRAM_ATTR isr() {
  button_time = millis();
 if (button_time - last_button_time > 250) {
      button1.numberKeyPresses++;
      button1.pressed = true;
     last_button_time = button_time;
}
}


void printTime() {
  display.clear();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_24);
  display.drawString(0,0, "Time: " + String(counter[0]) + ":" + String(counter[1]) + ":" + String(counter[2]));
  
  if (button1.pressed) {
    display.drawString(0, 30, "Button pressed!");
  }
  display.display();
}

void setup() {
  Serial.begin(9600);
  delay(200);
  Serial.println("Starting setup...");
  
  // Button initialization
  pinMode(button1.PIN, INPUT_PULLUP);
  attachInterrupt(button1.PIN, isr, FALLING);


  // Display initialization
  Serial.println("Display initialization...");
  display.init();
  display.clear();
  display.flipScreenVertically();
  display.setFont(ArialMT_Plain_24);
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.drawString(0,0, "dario.zip");
  display.display();
}


void loop() {
  currentTime = millis(); 
  // Button handling
  
  
  


  
  // Minute counter
  if(counter[1] == 60) {
    previousTime[2] = currentTime;
 
    // Reset all counters
    if(counter[0] == 59) {
      counter[0] = 0;
      counter[1] = 0;
      counter[2] = 0;
    }

    // Incrementa conteggio minuti
    counter[0]++;
    // Riporta a 0 conteggio secondi
    counter[1] = 0;
  
    Serial.println("Printing on screen...\n");
    
  }

  // Second counter
  if(currentTime > previousTime[1] + 1000) {
    previousTime[1] = currentTime;

    // Half-sec resettato
    counter[2] = 0;

    // Incrementa secondi
    counter[1]++;
    Serial.println("A second has passed.\n");
    // call print function here.
  }

  // Half-sec counter
  if(currentTime > previousTime[2] + 500){
    previousTime[2] = currentTime;
    counter[2]++;
    Serial.println("Half a second has passed.");Serial.println("\n");
    // call print function here.
    printTime();
  }

  if (button1.pressed) {
    Serial.println("Button pressed!");
    if (currentTime > previousTime[3] + 800 || previousTime[3] == 0) {
      previousTime[3] = currentTime;
      button1.pressed = false;
    }
  }
  

}

