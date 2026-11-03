#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <GxEPD2_4G.h>

#define EPD_CS   5
#define EPD_DC   17
#define EPD_RST  16
#define EPD_BUSY 4

GxEPD2_BW<GxEPD2_370, GxEPD2_370::HEIGHT> display(GxEPD2_370(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void setup() {
  Serial.begin(115200);
  display.init(115200);
  display.setRotation(1);

  // Force multiple full-screen refresh cycles to clear residual charge from position B
  for (int i = 0; i < 2; i++) {
    display.setFullWindow();
    display.firstPage();
    do {
      display.fillScreen(GxEPD_WHITE);
    } while (display.nextPage());
    delay(1000);

    display.firstPage();
    do {
      display.fillScreen(GxEPD_BLACK);
    } while (display.nextPage());
    delay(1000);
  }

  // Final clean white screen
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(30, 50);
    display.print("Display Cleared & Ready!");
  } while (display.nextPage());
  
  display.powerOff();
}

void loop() {}