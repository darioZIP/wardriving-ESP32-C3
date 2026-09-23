This is my CyberSec Bachelor Thesis Project. 
The objective is to create a portable device that will scan Wi-Fi Networks (Hashed name, Protection type), their position through a GPS Module, and save all this info on a microSD card.


Board being used: ESP32 DEVKIT C LAYOUT
More specifically, 38 PIN NODE MCU-32S


-- TODO
READ THIS CAREFULLY!
https://forum.arduino.cc/t/using-millis-for-timing-a-beginners-guide/483573

Note: the SSD1306 library I've been using so far seems to not be working well with platformio/pioarduino. 
-Seemed like some libraries were a decade-old. Fixed it by manually specifing the framework repository in the platform.ini file
platform = https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip
-I have then decided to change it for another one, developed my thingpulse. Important! Keep the board model as it is, since there seems not to be an official header/board for the ESP32 C3 Super Mini. 
- Default RX/TX Pins are wired to USB TTL! So not usable for comunication with the GPS Module.
- To collapse all functions in a file:
First press "CTRL + K", then "CTRL + 0" (NOT NUMPAD!)

- Sample file with all display printing functions:
/.pio/libdeps/esp32-c3-devkitm-1/ESP8266 and ESP32 OLED driver for SSD1306 displays/examples/SSD1306SimpleDemo/SSD1306SimpleDemo.ino

*Useful sources*
- https://lastminuteengineers.com

- handling-esp32-gpio-interrupts-tutorial/

- https://lastminuteengineers.com/handling-esp32-gpio-interrupts-tutorial/
- https://www.learncpp.com/cpp-tutorial/header-files/
- https://esp32io.com/tutorials/esp32-button
- https://alexlubbock.com/micro-sd-adapter-esp8266-esp32 

SSD1306 Display (Using default ESP32 pins)

Wemos Micro SD Card Shield pins:
D8 - SS
D7 - MOSI
D6 - MISO
D5 - CLK

*ESP32 C3 Pinouts*

- Right of USB-C Port
5V
GND
3v3
4 - GPIO4 - A4 - SCK
3 - GIOP3 - A3
2 - GPIO2 - A2
1 - GPIO1 - A1
0 - GPIO0 - A0

- Left of USB-C Port (Closest to furthest)
5 - MISO - A5 - GPIO5
6 - MOSI - GPIO6
7 - SS - GPIO7
8 - SDA - GPIO8
9 - SCL - GPIO9
10
20 - RX - GPIO20
21 - TX - GPIO21

-*Problem I am getting with sdCommand*
Inside initSD setup
[  2311][E][sd_diskio.cpp:201] sdCommand(): Card Failed! cmd: 0x00
[  2317][E][sd_diskio.cpp:817] sdcard_mount(): f_mount failed: (3) The physical drive cannot work
[  2626][E][sd_diskio.cpp:201] sdCommand(): Card Failed! cmd: 0x00
Card Mount Failed