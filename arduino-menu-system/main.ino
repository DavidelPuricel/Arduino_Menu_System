#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(32, 16, 2);

#define butonnext 13
#define butonback 12
#define butonselect 11
#define ledred 10
#define buzz 9
#define potpin A0

int menuIndex = 0;
int menuSize = 4;
bool lastNext = LOW;
bool lastBack = LOW;
bool lastSelect = LOW;
int statusNext = 0;
int statusBack = 0;
int statusSelect = 0;

int freq = 400;
bool statusBuzz = LOW; 
int lastMenuIndex = -1;

void setup() {
  pinMode(butonnext, INPUT);
  pinMode(butonback, INPUT);
  pinMode(butonselect, INPUT);
  pinMode(ledred, OUTPUT);
  pinMode(buzz, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  
  displayMenu();
}

void loop() {
  bool currentNext = digitalRead(butonnext);
  bool currentBack = digitalRead(butonback);
  bool currentSelect = digitalRead(butonselect);
  
  if (currentNext == HIGH && lastNext == LOW) {
    statusNext = 1; 
  }
  lastNext = currentNext;
  
  if (currentBack == HIGH && lastBack == LOW) {
    statusBack = 1;
  }
  lastBack = currentBack;
  
  if (currentSelect == HIGH && lastSelect == LOW) {
    statusSelect = 1;
  }
  lastSelect = currentSelect;

  if (statusNext) {
    menuIndex++;
    statusNext = 0; 
    delay(150);
  }
  
  if (statusBack) {
    menuIndex--;
    statusBack = 0; 
    delay(150);
  }

  if (statusSelect) {
    handleSelect();
    statusSelect = 0;
    delay(150);
  }
  
  if (menuIndex >= menuSize) {
    menuIndex = 0;
  }
  
  if (menuIndex < 0) {
    menuIndex = menuSize - 1;
  }

  if (menuIndex != lastMenuIndex) {
    displayMenu();
    lastMenuIndex = menuIndex;
  }
}

void displayMenu() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Menu: ");
  lcd.setCursor(0, 1);
  
  switch(menuIndex) {
    case 0: lcd.print("Light Red Led"); break;
    case 1: lcd.print("Change frequency"); break;
    case 2: lcd.print(statusBuzz ? "Buzz: ON" : "Turn buzz ON"); break;
    case 3: lcd.print("Hello"); break;
  }
}

void handleSelect() {
  switch(menuIndex) {
    case 0: 
      lcd.clear();
      lcd.print("Ledul este: ");
      delay(300);
      while(digitalRead(butonback) == LOW) {
        if(digitalRead(butonselect) == HIGH) {
          digitalWrite(ledred, !digitalRead(ledred));
          delay(250);
        }
        lcd.setCursor(0, 1);
        lcd.print(digitalRead(ledred) ? "APRINS " : "STINS  ");
        delay(50);
      }
      delay(300);
      break;
    
    case 1:
      lcd.clear();
      lcd.print("Frecventa: ");
      delay(300);
      while(digitalRead(butonback) == LOW && digitalRead(butonselect) == LOW) {
        freq = map(analogRead(potpin), 0, 1023, 100, 2000);
        lcd.setCursor(0, 1);
        lcd.print(freq);
        lcd.print(" Hz    ");
        if(statusBuzz) {
          tone(buzz, freq);
        }
        delay(100);
      }
      delay(300);
      break;
    
    case 2: 
      statusBuzz = !statusBuzz; 
      if (statusBuzz) tone(buzz, freq);
      else noTone(buzz);
      break;
    
    case 3:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Salutare!");
      lcd.setCursor(0, 1);
      lcd.print("Totul e ok.");
      delay(500);
      while(digitalRead(butonback) == LOW) {
        delay(10);
      }
      delay(300);
      break;
  }
  lastMenuIndex = -1; 
}
