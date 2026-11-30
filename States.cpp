#include "States.h"
#include "Internet_2.h"
#include "BadApple.h"

ProgramState currentState = MENU;
InternetState netState = NET_MENU;

void menuSelection(int selectedItem) {
  switch (selectedItem) {
    case 0:
      currentState = INTERNET_2;
      initInternet();
      break;
    case 1:
      currentState = BAD_APPLE;
      break;
  }
}

void netSelection(int selectedItem) {
  switch (selectedItem) {
    case 0:
      netState = MESSAGING;
      break;
    case 1:
      netState = GAME;
      break;
  }
}