#include <Arduino.h>
#include "State.h"

// Внешние объявления переменных из основного файла
extern Adafruit_SSD1306 display;
extern int seconds;
extern int startSeconds;
extern bool running;
extern unsigned long timer;
extern unsigned long tickTimer;
extern String userPassword;
extern String passwordInput;
extern bool passwordSet;
extern bool bombArmed;
extern int passwordAttempts;
extern const int MAX_ATTEMPTS;
extern bool isEnteringPassword;
extern const int DEADZONE;
extern unsigned long lastAction;
extern const int DEBOUNCE;
extern State currentState;

// === УСТАНОВКА ПАРОЛЯ ===
void drawSetPasswordScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(25, 0);
  display.print("SET PASS");
  
  display.setTextSize(2);
  display.setCursor(35, 16);
  for (int i = 0; i < 4; i++) {
    if (i < passwordInput.length()) {
      display.print("*");
    } else {
      display.print("_");
    }
    display.print(" ");
  }
  
  display.setTextSize(1);
  display.setCursor(5, 52);
  display.print("BTN1=1 BTN2=2 BTN3=3");
  
  display.display();
}

void handleSetPassword(bool btn1, bool btn2, bool btn3) {
  if (millis() - lastAction < 200) return;
  
  if (btn1 && passwordInput.length() < 4) {
    passwordInput += "1";
    lastAction = millis();
    drawSetPasswordScreen();
    tone(BUZZER, 600, 50);
  }
  if (btn2 && passwordInput.length() < 4) {
    passwordInput += "2";
    lastAction = millis();
    drawSetPasswordScreen();
    tone(BUZZER, 800, 50);
  }
  if (btn3 && passwordInput.length() < 4) {
    passwordInput += "3";
    lastAction = millis();
    drawSetPasswordScreen();
    tone(BUZZER, 1000, 50);
  }
  
  if (passwordInput.length() == 4) {
    userPassword = passwordInput;
    passwordSet = true;
    passwordInput = "";
    drawMessage("SET!", true);
    delay(1000);
    currentState = MENU;
    drawMenu();
  }
}

// === МЕНЮ ===
void drawMenu() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(40, 0);
  display.print("BOMB");
  
  display.setTextSize(2);
  display.setCursor(35, 12);
  int mins = seconds / 60;
  int secs = seconds % 60;
  if (mins < 10) display.print("0");
  display.print(mins);
  display.print(":");
  if (secs < 10) display.print("0");
  display.print(secs);
  
  display.setTextSize(1);
  display.setCursor(15, 52);
  display.print("JOY->STR");
  
  display.display();
}

void handleMenu(int joyX, int joyY, bool joyBtn) {
  if (millis() - lastAction < DEBOUNCE) return;
  
  if (joyX > 512 + DEADZONE) {
    seconds += 60;
    if (seconds > 3600) seconds = 3600;
    lastAction = millis();
    drawMenu();
  }
  if (joyX < 512 - DEADZONE) {
    seconds -= 60;
    if (seconds < 0) seconds = 0;
    lastAction = millis();
    drawMenu();
  }
  if (joyY > 512 + DEADZONE) {
    seconds += 1;
    if (seconds > 3600) seconds = 3600;
    lastAction = millis();
    drawMenu();
  }
  if (joyY < 512 - DEADZONE) {
    seconds -= 1;
    if (seconds < 0) seconds = 0;
    lastAction = millis();
    drawMenu();
  }

  if (joyBtn && seconds > 0) {
    lastAction = millis();
    while (!digitalRead(JOY_SW)) delay(10);
    currentState = STR_BOMB;
    drawStrScreen();
  }
}

// === АРМИРОВАНИЕ ===
void drawStrScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(35, 16);
  display.print("STR?");
  display.setCursor(10, 50);
  display.print("JOY CONFIRM");
  display.display();
}

void handleStrBomb(bool joyBtn) {
  if (joyBtn && millis() - lastAction > DEBOUNCE) {
    lastAction = millis();
    while (!digitalRead(JOY_SW)) delay(10);
    
    bombArmed = true;
    passwordAttempts = 0;
    isEnteringPassword = false;
    passwordInput = "";
    currentState = BOMB_STR;
    startTimer();
  }
}

// === БОМБА АКТИВНА ===
void drawBombScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.print("STR");
  
  display.setTextSize(2);
  display.setCursor(35, 12);
  int mins = seconds / 60;
  int secs = seconds % 60;
  if (mins < 10) display.print("0");
  display.print(mins);
  display.print(":");
  if (secs < 10) display.print("0");
  display.print(secs);
  
  int progress = 0;
  if (startSeconds > 0) {
    progress = map(seconds, 0, startSeconds, 0, SCREEN_WIDTH - 10);
  }
  display.drawRect(5, 54, SCREEN_WIDTH - 10, 6, SSD1306_WHITE);
  display.fillRect(6, 55, progress, 4, SSD1306_WHITE);
  
  display.setTextSize(1);
  display.setCursor(25, 44);
  display.print("JOY->ENTER CODE");
  
  display.display();
}

void drawBombScreenWithPassword() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.print("ENTER CODE");
  
  display.setTextSize(2);
  display.setCursor(35, 10);
  int mins = seconds / 60;
  int secs = seconds % 60;
  if (mins < 10) display.print("0");
  display.print(mins);
  display.print(":");
  if (secs < 10) display.print("0");
  display.print(secs);
  
  display.setTextSize(2);
  display.setCursor(35, 32);
  for (int i = 0; i < 4; i++) {
    if (i < passwordInput.length()) {
      display.print("*");
    } else {
      display.print("_");
    }
    display.print(" ");
  }
  
  display.setTextSize(1);
  display.setCursor(5, 52);
  display.print("1|2|3 = 1|2|3");
  
  display.display();
}

void handleBombStr(bool btn1, bool btn2, bool btn3, bool joyBtn) {
  if (running) {
    int currentInterval = map(seconds, 0, startSeconds, 100, 1000);
    currentInterval = constrain(currentInterval, 100, 1000);
    
    if (millis() - tickTimer >= currentInterval) {
      tickTimer = millis();
      tone(BUZZER, 800, 20);
    }
    
    if (millis() - timer >= 1000) {
      timer = millis();
      seconds--;
      
      if (isEnteringPassword) {
        drawBombScreenWithPassword();
      } else {
        drawBombScreen();
      }
      
      if (seconds <= 0) {
        running = false;
        currentState = EXPLOSION;
        triggerExplosion();
        return;
      }
    }
  }
  
  if (joyBtn && millis() - lastAction > DEBOUNCE) {
    lastAction = millis();
    while (!digitalRead(JOY_SW)) delay(10);
    
    if (!isEnteringPassword) {
      isEnteringPassword = true;
      passwordInput = "";
      drawBombScreenWithPassword();
    } else {
      isEnteringPassword = false;
      passwordInput = "";
      drawBombScreen();
    }
  }
  
  if (isEnteringPassword) {
    if (millis() - lastAction < 200) return;
    
    if (btn1 && passwordInput.length() < 4) {
      passwordInput += "1";
      lastAction = millis();
      drawBombScreenWithPassword();
      tone(BUZZER, 600, 50);
    }
    if (btn2 && passwordInput.length() < 4) {
      passwordInput += "2";
      lastAction = millis();
      drawBombScreenWithPassword();
      tone(BUZZER, 800, 50);
    }
    if (btn3 && passwordInput.length() < 4) {
      passwordInput += "3";
      lastAction = millis();
      drawBombScreenWithPassword();
      tone(BUZZER, 1000, 50);
    }
    
    if (passwordInput.length() == 4) {
      delay(300);
      checkPasswordDuringCountdown();
    }
  }
}

// === ТАЙМЕР ===
void startTimer() {
  running = true;
  startSeconds = seconds;
  timer = millis();
  tickTimer = millis();
  drawBombScreen();
}

// === ОБЕЗВРЕЖЕНО ===
void drawDisarmedScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(20, 20);
  display.print("DISARMED");
  display.setCursor(15, 50);
  display.print("JOY->MENU");
  display.display();
}

void handleDisarmed(bool joyBtn) {
  if (joyBtn && millis() - lastAction > DEBOUNCE) {
    lastAction = millis();
    while (!digitalRead(JOY_SW)) delay(10);
    seconds = 0;
    passwordAttempts = 0;
    isEnteringPassword = false;
    currentState = MENU;
    drawMenu();
  }
}

// === ВЗРЫВ ===
void triggerExplosion() {
  running = false;
  noTone(BUZZER);
  
  for (int i = 0; i < 5; i++) {
    tone(BUZZER, 200 + i * 200, 200);
    delay(200);
  }
  
  unsigned long explosionStart = millis();
  while (millis() - explosionStart < 3000) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    
    if ((millis() - explosionStart) / 200 % 2 == 0) {
      display.setCursor(25, 20);
      display.print("BOOM!");
    }
    
    display.display();
    delay(50);
  }
  
  noTone(BUZZER);
  seconds = 0;
  passwordAttempts = 0;
  isEnteringPassword = false;
  currentState = MENU;
  drawMenu();
}

void handleExplosion(bool joyBtn) {
  if (joyBtn && millis() - lastAction > DEBOUNCE) {
    lastAction = millis();
    noTone(BUZZER);
    seconds = 0;
    passwordAttempts = 0;
    isEnteringPassword = false;
    currentState = MENU;
    drawMenu();
  }
}

// === ВСПОМОГАТЕЛЬНЫЕ ===
void drawMessage(String msg, bool success) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(40, 20);
  display.print(msg);
  
  display.setCursor(25, 48);
  if (success) {
    display.print("OK");
  } else {
    display.print("ERR");
  }
  
  display.display();
  tone(BUZZER, success ? 1000 : 300, 200);
  delay(500);
  noTone(BUZZER);
}

void checkPasswordDuringCountdown() {
  if (passwordInput == userPassword) {
    bombArmed = false;
    running = false;
    isEnteringPassword = false;
    currentState = BOMB_DISARMED;
    drawMessage("SAFE!", true);
    delay(1000);
    drawDisarmedScreen();
  } else {
    passwordAttempts++;
    if (passwordAttempts >= MAX_ATTEMPTS) {
      currentState = EXPLOSION;
      running = false;
      drawMessage("BOOM!", false);
      delay(800);
      triggerExplosion();
    } else {
      drawMessage("ERR!", false);
      delay(800);
      passwordInput = "";
      drawBombScreenWithPassword();
    }
  }
}