#include "BadApple.h"
#include "States.h"
#include "Buttons.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern ProgramState currentState;
extern Adafruit_SSD1306 display;

void playBadApple() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("BAD APPLE");
  display.display();

  if(buttonPressed(BTN_BACK)) currentState = MENU;
}