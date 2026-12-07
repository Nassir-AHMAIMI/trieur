#include <Arduino.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

const int BP0 = 0;
const int BP1 = 2;
const int BP2 = 12;
const int POT = 33;

const int PWM = 27;
const int SLEEP = 25;
const int PHASE = 26;


int etatBP0;
int etatBP1;
int etatBP2;
int etatPOT;

void setup() {
  pinMode(BP0, INPUT_PULLUP);
  pinMode(BP1, INPUT_PULLUP);
  pinMode(BP2, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.printf("Test : \n");
  
  Wire1.setPins(15, 5);
  lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
  lcd.setRGB(255, 0, 0);

  ledcAttach(PWM, 25000, 11);

  pinMode(SLEEP, OUTPUT);
  pinMode(PHASE, OUTPUT);

  digitalWrite(SLEEP, HIGH);
  digitalWrite(PHASE, LOW);
}

void loop() {
  etatBP0 = digitalRead(BP0);
  etatBP1 = digitalRead(BP1);
  etatBP2 = digitalRead(BP2);

  Serial.printf("BP0: %d, BP1: %d, BP2: %d, POT: %4d\n", etatBP0, etatBP1, etatBP2, etatPOT);
  delay(100);

  etatPOT = analogRead(POT);
  lcd.setCursor(0, 0);
  lcd.printf("POT: %4d", etatPOT);

  ledcWrite(PWM, 250);
}
