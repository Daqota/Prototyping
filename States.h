#ifndef States.h
#define States.h

#include <Arduino.h>

enum ProgramState {
  MENU,
  INTERNET_2,
  BAD_APPLE
};

enum InternetState {
  NET_MENU,
  MESSAGING,
  GAME
};

void menuSelection(int selectedItem);
void netSelection(int selectedItem);

#endif