// TODO! dismantle timestamp array. And refactor it to using the timestamp struct.

// Libraries inclusion
#include <Arduino.h>
#include "main.h"
#include <Wire.h>
#include "SSD1306Wire.h"
#include <ezButton.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>
#include <string>
#include <format>
#include "displayPopulate.h"
#include "sdFunctions.h"
#include "wifiModule.h"
//#include "WiFi.h" Locally in wifiModule.h
using namespace std;

int wifiCount = -3;
// Struct for pins definition
struct {
  struct { // Left (3.3V) to right (GND) of SD Shield
    int CS = 13;
    int MOSI = 26;
    int SCK = 14;
    int MISO = 27;
  } sd;

  struct { 
    int RX = 35;
    int TX = 32;
  } gps;

  struct {
    int SDA = 33;
    int SCL = 25;
  } display;

} pin;

// Display definitions
// #include "gpsTest.h"

//  Initializing screen object 'display'
inline SSD1306Wire display(0x3c, pin.display.SDA, pin.display.SCL);


/* old SPI variabiles TO BE REMOVED 
#define REASSIGN_PINS
#define sck 4
#define miso 5
#define mosi 6
#define cs 7
*/
uint8_t cardType;

// The TinyGPSPlus object
TinyGPSPlus gps;
// The serial connection to the GPS device
// !!! Should I switch to Hardware Serial when using the dedicated PINS?
SoftwareSerial ss(pin.gps.RX, pin.gps.TX);

// BUTTON VARIABLES
ezButton button1(0);
ezButton button2(1);
#define DEBOUNCE_TIME = 100
int buttonCooldown = 25;
// Not necessary right now. Needs to be populated.
// struct buttonStats {
//};
int lastPressed = 0;
unsigned long last_button_time = 0;
// variables to keep track of the timing of recent interrupts || To be shared between all buttons.
unsigned long button_time = 0;
unsigned long previousTime;


// Calculates start X coordinate so that it is right-centered.
int calculateOffsetRight(const int &valueWidth)
{
  return displaySpec.width - (valueWidth);
}

// Calculates the width of the input (Supports String, string and double)
int calculateWidth(const String &inputString)
{
  return calculateOffsetRight(display.getStringWidth(inputString.c_str()));
}
int calculateWidth(const std::string &inputString)
{
  return calculateOffsetRight(display.getStringWidth(inputString.c_str()));
}
int calculateWidth(const int16_t &number)
{

  int tmp = calculateOffsetRight(display.getStringWidth(String(number)));
  return tmp;
}

int calculateWidth(const double &number)
{
  return calculateOffsetRight(display.getStringWidth(String(number, 5)));
}


void pupulateDisplay() {
  if (currentScreen = 1) {
    // Main screen with clock, coordinates and map.
  }
}

void displayLocation()
{
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_10);
  display.drawString(calculateWidth(position.latitude), 20, "" + String(position.latitude, 5));
  display.drawString(0, 20, "" + String(position.longitude, 5));
  display.drawString(0, 30, "" + String(position.altitude, 5));
}

void displayTime()
{
  display.clear();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_24);
  display.drawString(0, 0, "Time: " + String(counter.min) + ":" + String(counter.sec));
  displayLocation();

  if (lastPressed != 0)
  {
    display.drawString(0, 30, "BTN" + String(lastPressed));
  }
  display.display();
}

// Updates last time an action was done (example button pressed)
// NEEDS TO BE FIXED!
/*
void lastTime(std::string i){
  position.i = currentTime;
}
  */

// hardcoded to previousTime array.
bool compareTime(unsigned long i, unsigned long y)
{
  if (i < y)
  {
    return false;
  }

  return true;
}

void timeCounter()
{
  // Reset all counters
  if (counter.min == 59)
  {
    counter.min = 0;
    counter.sec = 0;
  }
  // Minute counter
  if (counter.sec == 59)
  {
    // Incrementa conteggio minuti
    counter.min++;
    // Riporta a 0 conteggio secondi
    counter.sec = 0;
    Serial.println("Printing on screen...\n");
  }
  // Second counter
  if (currentTime > timestamp.sec + refreshRate.second)
  {
    Serial.println("");
    // Updates seconds timestamp.
    timestamp.sec = currentTime;
    // Increase seconds counter.
    counter.sec++;
    Serial.printf("Second passed. Count: %d\n",counter.sec);
  }

  // Counts up to 5 seconds. Super unoptimized!
  if (currentTime > timestamp.fivesec + refreshRate.fivesec) {
    timestamp.fivesec = currentTime;
    Serial.println("5 Seconds have passed");
}

}


void buttonCheck()
{
  if (button1.isPressed())
  {
    timestamp.btn = currentTime;
    Serial.println("Button1 pressed");
    lastPressed = 1;
  }

  if (button2.isPressed())
  {
    timestamp.btn = currentTime;
    Serial.println("Button2 pressed");
    lastPressed = 2;
  }

  // Forget last pressed button.
  if (compareTime(0, 1000))
  {
    lastPressed = 0;
  }
}

// MicroSD Functions
void listDir(fs::FS &fs, const char *dirname, uint8_t levels)
{
  Serial.printf("Listing directory: %s\n", dirname);

  File root = fs.open(dirname);
  if (!root)
  {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory())
  {
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file)
  {
    if (file.isDirectory())
    {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels)
      {
        listDir(fs, file.name(), levels - 1);
      }
    }
    else
    {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

void createDir(fs::FS &fs, const char *path)
{
  Serial.printf("Creating Dir: %s\n", path);
  if (fs.mkdir(path))
  {
    Serial.println("Dir created");
  }
  else
  {
    Serial.println("mkdir failed");
  }
}

void removeDir(fs::FS &fs, const char *path)
{
  Serial.printf("Removing Dir: %s\n", path);
  if (fs.rmdir(path))
  {
    Serial.println("Dir removed");
  }
  else
  {
    Serial.println("rmdir failed");
  }
}

void readFile(fs::FS &fs, const char *path)
{
  Serial.printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if (!file)
  {
    Serial.println("Failed to open file for reading");
    return;
  }

  Serial.print("Read from file: ");
  while (file.available())
  {
    Serial.write(file.read());
  }
  file.close();
}

void writeFile(fs::FS &fs, const char *path, const char *message)
{
  Serial.printf("Writing file: %s\n", path);

  File file = fs.open(path, FILE_WRITE);
  if (!file)
  {
    Serial.println("Failed to open file for writing");
    return;
  }
  if (file.print(message))
  {
    Serial.println("File written");
  }
  else
  {
    Serial.println("Write failed");
  }
  file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message)
{
  Serial.printf("Appending to file: %s\n", path);

  File file = fs.open(path, FILE_APPEND);
  if (!file)
  {
    Serial.println("Failed to open file for appending");
    return;
  }
  if (file.print(message))
  {
    Serial.println("Message appended");
  }
  else
  {
    Serial.println("Append failed");
  }
  file.close();
}

void renameFile(fs::FS &fs, const char *path1, const char *path2)
{
  Serial.printf("Renaming file %s to %s\n", path1, path2);
  if (fs.rename(path1, path2))
  {
    Serial.println("File renamed");
  }
  else
  {
    Serial.println("Rename failed");
  }
}

void deleteFile(fs::FS &fs, const char *path)
{
  Serial.printf("Deleting file: %s\n", path);
  if (fs.remove(path))
  {
    Serial.println("File deleted");
  }
  else
  {
    Serial.println("Delete failed");
  }
}

void testFileIO(fs::FS &fs, const char *path)
{
  File file = fs.open(path);
  static uint8_t buf[512];
  size_t len = 0;
  uint32_t start = millis();
  uint32_t end = start;
  if (file)
  {
    len = file.size();
    size_t flen = len;
    start = millis();
    while (len)
    {
      size_t toRead = len;
      if (toRead > 512)
      {
        toRead = 512;
      }
      file.read(buf, toRead);
      len -= toRead;
    }
    end = millis() - start;
    Serial.printf("%u bytes read for %u ms\n", flen, end);
    file.close();
  }
  else
  {
    Serial.println("Failed to open file for reading");
  }

  file = fs.open(path, FILE_WRITE);
  if (!file)
  {
    Serial.println("Failed to open file for writing");
    return;
  }

  size_t i;
  start = millis();
  for (i = 0; i < 2048; i++)
  {
    file.write(buf, 512);
  }
  end = millis() - start;
  Serial.printf("%u bytes written for %u ms\n", 2048 * 512, end);
  file.close();
}

void initSD()
{
  Serial.println("Inside initSD setup");

  if (cardType == CARD_NONE)
  {
    Serial.println("No SD card attached");
    return;
  }

  Serial.print("SD Card Type: ");
  if (cardType == CARD_MMC)
  {
    Serial.println("MMC");
  }
  else if (cardType == CARD_SD)
  {
    Serial.println("SDSC");
  }
  else if (cardType == CARD_SDHC)
  {
    Serial.println("SDHC");
  }
  else
  {
    Serial.println("UNKNOWN");
  }

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.print("SD Card Size: ");
  Serial.print(cardSize);
  Serial.println("MB");

  listDir(SD, "/", 0);
  removeDir(SD, "/mydir");
  createDir(SD, "/mydir");
  deleteFile(SD, "/hello.txt");
  writeFile(SD, "/hello.txt", "Hello ");
  appendFile(SD, "/hello.txt", "World!\n");
  listDir(SD, "/", 0);
}

void printLocation()
{
  Serial.println("GPS Clock: " + String(gps.time.value()));
  Serial.println("Signal Strenght: " + String(gps.satellites.value()));
  Serial.println("Chars processed: " + String(gps.charsProcessed()));
  // 3. Print the data (only if the GPS has a valid fix)
  if (gps.location.isValid())
  {
    Serial.print(F("Latitude: "));
    position.latitude = gps.location.lat();
    Serial.print(position.latitude, 6);

    Serial.print(F(", Longitude: "));
    position.longitude = gps.location.lng();
    Serial.print(position.longitude, 6);
    Serial.print(F(", Altitude: "));
    position.altitude = gps.altitude.meters(),
    Serial.print(position.altitude);
    Serial.println("");
  }

  else
  {

    Serial.println(F("Invalid/Searching for GPS signal..."));
    position.latitude = gps.location.lat();
    position.longitude = gps.location.lng();
    
    Serial.print("|LAT: " + String(position.latitude, 6));
    Serial.print("|LGT: " + String(position.longitude, 6));
    Serial.println("");
  }
}

void setup()
{
  Serial.begin(9600);
  delay(1000);
  Serial.println("Starting setup...");
  Serial.println("Buttons: " + String(feature.buttons));
  Serial.println("GPS: " + String(feature.gps));
  Serial.println("MicroSD: " + String(feature.sd));

  if (feature.gps == true)
  { // Starting GPS Module
    Serial.println("Init GPS...");
    ss.begin(GPSBaud);
  }

  if (feature.buttons == true)
  {
    // Button init
    Serial.println("Init buttons...");
    button1.setDebounceTime(buttonCooldown);
    button2.setDebounceTime(buttonCooldown);
  }

  if (feature.sd == true)
  {
    Serial.println("init SD...");
    SPI.begin(pin.sd.SCK, pin.sd.MISO, pin.sd.MOSI, pin.sd.CS);
    if (!SD.begin(pin.sd.CS))
    {
      Serial.println("Card Mount Failed");
      return;
    }
    cardType = SD.cardType();

    if (cardType == CARD_NONE)
    {
      Serial.println("No SD card attached");
    }
    initSD(); 


  }
  // Display init
  if (feature.screen == true)
  {
    Serial.println("Display initialization...");
    displaySpec.width = display.getWidth();
    displaySpec.height = display.getHeight();
    Serial.printf("Display Resolution: %dx%d", displaySpec.width, displaySpec.height);
    display.init();
    display.clear();
    display.flipScreenVertically();
    display.setFont(ArialMT_Plain_24);
    display.setTextAlignment(TEXT_ALIGN_LEFT);
    display.drawString(0, 0, "dario.zip");
    display.display();
  }

  // Wifi init
  if (feature.wifi.wifiEnabled == true) {
    
    Serial.println("Enabling WiFi Module. Disconnecting from precious connection");
    wifiModule::init();
    wifiModule::insideWifi();  // Test function in wifiModule.cpp
  }


  Serial.println("Waiting before going into loop()...");
  delay(1500);
}

void loop()
{
  currentTime = millis();
  timeCounter(); // Internally keeps track of time
  

  // Checks button status
  if (feature.buttons == true)
  {
    button1.loop();
    button2.loop();
    int button1_state = button1.getState(); // the state after debounce
    int button2_state = button2.getState(); // the state after debounce
  }

 
  if (feature.screen == true) {
    // Each second, call screenDisplay.
  if (currentTime > timestamp.display + refreshRate.second) {
    Serial.println("");
    timestamp.display = currentTime;
    screenDisplay();
  }
  }

  if (feature.sd == true) {

    if (currentTime > timestamp.sd + refreshRate.second) {
      timestamp.sd = currentTime;
      uint64_t cardSize = SD.cardSize() / (1024 * 1024);
      Serial.print("SD Card Size: ");
      Serial.print(cardSize);
      Serial.println("MB"); 
    }
  }

  if (feature.wifi.wifiEnabled == true) {
    if (currentTime > timestamp.wifi.scan + refreshRate.tensec) {
      timestamp.wifi.scan = currentTime;
      Serial.println("Init new wifi scan...");
      wifiModule::scan();
    }

    if (currentTime >  timestamp.wifi.show + 4000) {
      timestamp.wifi.show = currentTime;
      Serial.println("Checking if scan done.");
      wifiModule::show();
    }
  }

  if (feature.gps == true)
  {
    // Fetches data from GPS Module | Should be non blocking.
    while (ss.available() > 0)
    {
      if (gps.encode(ss.read()))
        ;
      if (feature.screen==true) {
        display.drawString(54,0,"Encoding GPS...");
        display.display();
      }
        
    }

    // When data is ready, grab it each 'refreshRate.position' seconds.
    if (currentTime >= timestamp.position + refreshRate.position)
    {
      timestamp.position = currentTime; // Reset the timer-
      printLocation();

      // NOTE: This needs to be improved.
      if (feature.screen == true)
      {
        
        //displayLocation();
      }
    }

    // Checks if GPS module is connected.
    if (millis() > 5000 && gps.charsProcessed() < 10)
    {
      Serial.println(F("No GPS detected: check wiring."));
    }
  }

  // Checks for which button has been pressed.
  if (feature.buttons == true)
  {
    buttonCheck();
  }
}
