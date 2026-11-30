#include "Buttons.h"

void initButtons() {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
}

unsigned long lastPress[4] = {0, 0, 0, 0};
bool buttonPressed(int pin) {
  int index = 4;
  switch(pin) {
    case BTN_UP:
      index = 0;
      break;
    case BTN_DOWN:
      index = 1;
      break;
    case BTN_SELECT:
      index = 2;
      break;
    case BTN_BACK:
      index = 3;
      break;
    default:
      Serial.println("index error");
      break;
  }
  if(digitalRead(pin) == LOW) {
    if(millis() - lastPress[index] > 200) {
      //Serial.println(index);
      lastPress[index] = millis();
      return true;
    }
  }
  return false;
}