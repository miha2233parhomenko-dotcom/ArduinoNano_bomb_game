#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "State.h"

// ----- Настройки дисплея -----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ----- Джойстик -----
#define JOY_X A0
#define JOY_Y A1
#define JOY_SW 2
#define BUZZER 3

// ----- Кнопки для пароля (фиксированные цифры) -----
#define BTN1 4
#define BTN2 5
#define BTN3 6

// ----- Переменные таймера -----
int seconds = 0;
int startSeconds = 0;
bool running = false;
unsigned long timer = 0;
unsigned long tickTimer = 0;

// ----- Переменные пароля -----
String userPassword = "";
String passwordInput = "";
bool passwordSet = false;
bool bombArmed = false;
int passwordAttempts = 0;
const int MAX_ATTEMPTS = 3;
bool isEnteringPassword = false;

// ----- Управление -----
const int DEADZONE = 200;
unsigned long lastAction = 0;
const int DEBOUNCE = 200;

// ----- Состояния -----
State currentState = SET_PASSWORD;

// Прототипы функций
void drawSetPasswordScreen();
void drawMenu();
void drawStrScreen();
void drawBombScreen();
void drawBombScreenWithPassword();
void drawDisarmedScreen();
void drawMessage(String msg, bool success);
void handleSetPassword(bool btn1, bool btn2, bool btn3);
void handleMenu(int joyX, int joyY, bool joyBtn);
void handleStrBomb(bool joyBtn);
void handleBombStr(bool btn1, bool btn2, bool btn3, bool joyBtn);
void handleDisarmed(bool joyBtn);
void handleExplosion(bool joyBtn);
void startTimer();
void triggerExplosion();
void checkPasswordDuringCountdown();

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;);
  }
  display.clearDisplay();
  display.display();
  
  randomSeed(analogRead(A3));
  drawSetPasswordScreen();
}

void loop() {
  bool joyBtn = !digitalRead(JOY_SW);
  bool btn1 = !digitalRead(BTN1);
  bool btn2 = !digitalRead(BTN2);
  bool btn3 = !digitalRead(BTN3);
  
  int joyX = analogRead(JOY_X);
  int joyY = analogRead(JOY_Y);

  switch(currentState) {
    case SET_PASSWORD:
      handleSetPassword(btn1, btn2, btn3);
      break;
    case MENU:
      handleMenu(joyX, joyY, joyBtn);
      break;
    case STR_BOMB:
      handleStrBomb(joyBtn);
      break;
    case BOMB_STR:
      handleBombStr(btn1, btn2, btn3, joyBtn);
      break;
    case BOMB_DISARMED:
      handleDisarmed(joyBtn);
      break;
    case EXPLOSION:
      handleExplosion(joyBtn);
      break;
  }
}