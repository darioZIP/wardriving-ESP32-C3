#pragma once
#include <Arduino.h>
#include "SSD1306Wire.h"

inline int testVar;
inline int currentScreen = 1;
extern int wifiCount;
extern SSD1306Wire display;
int calculateWidth(const double &number);

inline struct positionStruct
{
  double latitude = 0;
  double longitude = 0;
  double altitude = 0;
  int refreshRate = 5000; // How often positionition will be fetched by module.
} position;

inline struct timestampStruct
{
  unsigned long gpsFetch = 0;
  unsigned long position = 0;
  unsigned long btn = 0;
  unsigned long btn1 = 0;
  unsigned long btn2 = 0;
  unsigned long sec = 0;
  unsigned long fivesec = 0;
  unsigned long display = 0;
  unsigned long sd = 0;
  struct {
  unsigned long scan = 0;
  unsigned long show = 0;
  } wifi;
  
} timestamp;

inline struct refreshrateStruct
{
  int position = 5000;
  int second = 1000;
  int fivesec = 5000;
  int halfsec = 500;
  int tensec = 10000;
} refreshRate;

inline struct counterStruct
{
  int sec = 0;
  int min = 0;
} counter;

inline struct featureStruct
{
  bool gps = false;
  bool screen = false;
  bool sd = false;
  bool buttons = false;
  bool menu = false;
  // Screen 1. Contains (Clock,coordinates,map)
  struct
  {
    bool time = true;
    bool lat = true;
    bool lgt = true;
    bool alt = true;
    bool map = true;
  } screen1;

  // WiFi 
  struct {
    bool wifiEnabled = true;
    bool secType = true;
  } wifi;


} feature;

inline struct displayStruct
{
  int width;
  int height;
} displaySpec;

// INTERNAL CLOCK VARIABLES
inline unsigned long currentTime = 0; // Current time, fetched from millis()
inline unsigned long previousTimeGPS = 0;
inline int pollingRate = 20; // Used to choose how often to poll button state.



// GPS Vars etc.
static const int RXPin = 21, TXPin = 20; // !Make sure RX GPS -> TX ESP and vice versa.
static const uint32_t GPSBaud = 9600;