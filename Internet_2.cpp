#include "Internet_2.h"
#include "States.h"
#include "Buttons.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern InternetState netState;
extern ProgramState currentState;
extern Adafruit_SSD1306 display;

int setPin = 5;
const char* internetItems[] = {
  "MESSAGING",
  "GAME"
};

const int netLength = 2;
int netItem = 0;

void initInternet() {
  Serial2.begin(9600, SERIAL_8N1, 16, 17);
  pinMode(setPin, OUTPUT);
  digitalWrite(setPin, HIGH);
  
}

void endInternet() {
  Serial2.end();
}

void internet_2() {
    switch (netState) {
    case NET_MENU:
      netMenu();
      break;
    case MESSAGING:
      messaging();
      break;
    case GAME:
      ticTacToe();
      break;
  }
}

void netMenu() {

  if(buttonPressed(BTN_UP)) netItem++;
  if(netItem >= netLength) netItem = 0;
  if(buttonPressed(BTN_DOWN)) netItem--;
  if(netItem < 0) netItem = netLength - 1;
  if(buttonPressed(BTN_SELECT)) netSelection(netItem);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("INTERNET_2");
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  for(int i = 0; i < netLength; i++) {
    int y = 17 + (i * 14);
    if(i == netItem) {
    display.fillRect(0, y - 1, 128, 10, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    }
    else {
    display.setTextColor(SSD1306_WHITE);
    }

    display.setCursor(4, y);
    display.print(internetItems[i]);
  }
  display.display();

  if(buttonPressed(BTN_BACK)) {
    endInternet();
    currentState = MENU;
  }
}

String messages[5] = {};
void messaging() {

  String name = "John: ";
  if (Serial.available()){
    String message = Serial.readString();
    Serial2.print(message);
    message = "You: " + message;
    messages[4] = messages[3];
    messages[3] = messages[2];
    messages[2] = messages[1];
    messages[1] = messages[0];
    messages[0] = message;
  }
  if (Serial2.available()){
    String message = name + Serial2.readString();
    Serial.print(message);
    messages[4] = messages[3];
    messages[3] = messages[2];
    messages[2] = messages[1];
    messages[1] = messages[0];
    messages[0] = message;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("MESSAGING");
  display.drawRect(0, 16, 128, 48, SSD1306_WHITE);
  display.setTextSize(1);
  for(int i; i < 5; i++){
    display.setCursor(4, 54 - i * 9);
    display.print(messages[i]);
  }

  display.display();

  if(buttonPressed(BTN_BACK)) netState = NET_MENU;
}

String board[3][3] = {
  {"1a","1b","1c"},
  {"2a","2b","2c"},
  {"3a","3b","3c"}
};
bool turn = true;
bool win = false;
void ticTacToe() {
  String play = "";

  if(!win && turn && Serial.available()) {
    play = Serial.readString();
    play.trim();
  }
  else if(!win && !turn && Serial2.available()) {
    play = Serial2.readString();
    play.trim();
  }

  if(!win && play.length() > 0) {
    String xo = turn ? "x" : "o";
    bool validMove = true;

    if     (play == "1a" && board[0][0] != "x" && board[0][0] != "o") board[0][0] = xo;
    else if(play == "1b" && board[0][1] != "x" && board[0][1] != "o") board[0][1] = xo;
    else if(play == "1c" && board[0][2] != "x" && board[0][2] != "o") board[0][2] = xo;
    else if(play == "2a" && board[1][0] != "x" && board[1][0] != "o") board[1][0] = xo;
    else if(play == "2b" && board[1][1] != "x" && board[1][1] != "o") board[1][1] = xo;
    else if(play == "2c" && board[1][2] != "x" && board[1][2] != "o") board[1][2] = xo;
    else if(play == "3a" && board[2][0] != "x" && board[2][0] != "o") board[2][0] = xo;
    else if(play == "3b" && board[2][1] != "x" && board[2][1] != "o") board[2][1] = xo;
    else if(play == "3c" && board[2][2] != "x" && board[2][2] != "o") board[2][2] = xo;
    else validMove = false;

    if(validMove) {
      turn = !turn;
    }
  }

  display.clearDisplay();

  for(int i = 0; i < 3; i++) {
    if(board[i][0] == board[i][1] && board[i][0] == board[i][2]) {
      win = true;
      display.drawLine(48 + 16 * i, 16, 48 + 16 * i, 64, SSD1306_WHITE);
    }
    if(board[0][i] == board[1][i] && board[0][i] == board[2][i]) {
      win = true;
      display.drawLine(40, 24 + 16 * i, 88, 24 + 16 * i, SSD1306_WHITE);
    }
  }
  if(board[0][0] == board[1][1] && board[0][0] == board[2][2]) {
    win = true;
    display.drawLine(40, 16, 86, 64, SSD1306_WHITE);
  }
  if(board[0][2] == board[1][1] && board[0][2] == board[2][0]) {
    win = true;
    display.drawLine(40, 64, 86, 16, SSD1306_WHITE);
  }

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  for(int i = 0; i < 3; i++) {
    for(int j = 0; j < 3; j++) {
      display.setCursor(44 + 16 * i, 20 + 16 * j);
      display.print(board[i][j]);
    }
  }
  display.drawRect(0, 16, 128, 48, SSD1306_WHITE);
  display.drawLine(56, 16, 56, 64, SSD1306_WHITE);
  display.drawLine(72, 16, 72, 64, SSD1306_WHITE);
  display.drawLine(40, 32, 86, 32, SSD1306_WHITE);
  display.drawLine(40, 48, 86, 48, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("GAME");
  display.display();

  if(buttonPressed(BTN_BACK)) {
    board[0][0] = "1a";
    board[0][1] = "1b";
    board[0][2] = "1c";
    board[1][0] = "2a";
    board[1][1] = "2b";
    board[1][2] = "2c";
    board[2][0] = "3a"; 
    board[2][1] = "3b";
    board[2][2] = "3c";
    turn = true;
    win = false;
    netState = NET_MENU;
  }
}