#include "Menu.h"
#include "States.h"
#include "Buttons.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern ProgramState currentState;
extern Adafruit_SSD1306 display;

const char* menuItems[] = {
  "INTERNET_2",
  "BAD_APPLE"
};

const int menuLength = 2;
int selectedItem = 0;

void handleMenu() {
  if(buttonPressed(BTN_UP)) selectedItem++;
  if(selectedItem >= menuLength) selectedItem = 0;
  if(buttonPressed(BTN_DOWN)) selectedItem--;
  if(selectedItem < 0) selectedItem = menuLength - 1;
  if(buttonPressed(BTN_SELECT)) menuSelection(selectedItem);
  drawMenu();
}

void drawMenu() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("FUNCTIONS");
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  for(int i = 0; i < menuLength; i++) {
    int y = 17 + (i * 14);
    if(i == selectedItem) {
    display.fillRect(0, y - 1, 128, 10, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    }
    else {
    display.setTextColor(SSD1306_WHITE);
    }

    display.setCursor(4, y);
    display.print(menuItems[i]);
  }
  display.display();
}
