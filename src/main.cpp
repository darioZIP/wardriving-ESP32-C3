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


//
// BUTTON VARIABLES 
ezButton button1(4);
ezButton button2(3);
#define DEBOUNCE_TIME = 100
int buttonCooldown = 25;
// Not necessary right now. Needs to be populated.
//struct buttonStats {  
//};
int lastPressed = 0;
unsigned long last_button_time = 0;
//variables to keep track of the timing of recent interrupts || To be shared between all buttons.
unsigned long button_time = 0;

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

// Updates last time an action was done (example button pressed)
void lastTime(int i){
  previousTime[i] = currentTime;
}

// hardcoded to previousTime array.
bool compareTime(int i, int y){
if (currentTime < previousTime[i] + y)
  {
    return false;
  }

return true;
}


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
  lastTime(0);
  Serial.println("Button1 pressed");
  lastPressed = 1;
  }

  if (button2.isPressed()) {
    lastTime(0),
    Serial.println("Button2 pressed");
    lastPressed = 2;
  }
  
  // Forget last pressed button.
  if (compareTime(0,1000)) {
    lastPressed = 0;
  }
  
  /*
  // After one sec, forget last button pressed.
  if(currentTime > previousTime[0] + 1000) {
    lastPressed = 0;
  }
  */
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


