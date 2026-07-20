// Libraries inclusion
#include <Arduino.h>
#include <Wire.h>
#include "SSD1306Wire.h"
#include <ezButton.h>



// Initializing screen object 'display'
SSD1306Wire display(0x3c, SDA, SCL);

// INTERNAL CLOCK VARIABLES
unsigned long currentTime = 0; // Current time, fetched from millis() 
int pollingRate= 20; // Used to choose how often to poll button state.
// {button press, second, minute}
unsigned long previousTime[4] = {0}; // Previous time when action got executed.

int counter[3] = {0}; // HH:MM:SS

// BUTTON VARIABLES
struct Button {
  const uint8_t PIN;
  volatile uint32_t numberKeyPresses;
  volatile bool pressed;
};

ezButton button1(4);
ezButton button2(3);
#define DEBOUNCE_TIME = 100
int buttonCooldown = 25;
int lastPressed = 0;

//variables to keep track of the timing of recent interrupts || To be shared between all buttons.
volatile unsigned long button_time = 0;
volatile unsigned long last_button_time = 0;

void printTime() {
  display.clear();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_24);
  display.drawString(0,0, "Time: " + String(counter[0]) + ":" + String(counter[1]) + ":" + String(counter[2]));
  
  if (lastPressed != 0) {
    display.drawString(0, 30, "BTN" + String(lastPressed));
  }
  display.display();
}


// Functions here:
/*
// function stored in IRAM (Faster than loading from cache)
void IRAM_ATTR isr() {
   button_time = millis();
   // Debounce. Will ignore any input for 200ms since last recored press.
 if (button_time > last_button_time + buttonCooldown) {
      button1.numberKeyPresses++;
      button1.pressed = true;
     last_button_time = button_time;
}
}
*/



void setup() {
  Serial.begin(9600);
  delay(200);
  Serial.println("Starting setup...");
  
  // Button initialization
  //pinMode(button1.PIN, INPUT_PULLUP);
  //pinMode(button2.PIN,INPUT_PULLUP);
  //attachInterrupt(button1.PIN, isr, FALLING);
  //attachInterrupt(button2.PIN, isr, FALLING);

  button1.setDebounceTime(buttonCooldown);
  button2.setDebounceTime(buttonCooldown);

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
  
  // Initializes button state check. 
  button1.loop();
  button2.loop();
  int button1_state = button1.getState();  // the state after debounce
  int button2_state = button2.getState();  // the state after debounce
  
  // Checks for which button has been pressed.
  if (button1.isPressed()) {
  Serial.println("Button1 pressed");
  lastPressed = 1;
  }

  if (button2.isPressed()) {
    Serial.println("Button2 pressed");
    lastPressed = 2;
  }
  
  // Implemented poll for unlimited amount of buttons.
  // Each 20ms, check status of buttons.
  // if (currentTime > previousTime[0] + pollingRate) {
  //     previousTime[0] = currentTime; // each xx ms, update previousTime[0].
  //       // get button state after debounce
  //   // Check if button1 is pressed.
  //   if (button1.isPressed()) {
  //   printTime();
  //   Serial.println("Button pressed.");
  // }
  // }
  
  
  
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
}


