#ifndef Buttons.h
#define Buttons.h

#include <Arduino.h>

#define BTN_UP 12
#define BTN_DOWN 27
#define BTN_SELECT 14
#define BTN_BACK 13

void initButtons();
bool buttonPressed(int pin);

#endif