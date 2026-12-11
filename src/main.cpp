#include <Arduino.h>
#include "rgb_lcd.h"
#include <ESP32Encoder.h>


rgb_lcd lcd;
ESP32Encoder encoder;

const int BP0 = 0;
const int BP1 = 2;
const int BP2 = 12;
const int POT = 33;

const int PWM = 27;
const int SLEEP = 25;
const int PHASE = 26;

const int ENCODER_A = 23;
const int ENCODER_B = 19;

const int IR0 = 36;



int etatBP0;
int etatBP1;
int etatBP2;
int etatPOT;
int etatIR0;

int etat = 1;
int pas = 1;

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

  encoder.attachHalfQuad ( ENCODER_A, ENCODER_B );
  encoder.setCount ( 4095 );


}

void loop() {
  etatBP0 = digitalRead(BP0);
  etatBP1 = digitalRead(BP1);
  etatBP2 = digitalRead(BP2);


  Serial.printf("BP0: %d, BP1: %d, BP2: %d, POT: %4d, IR0: %d\n", etatBP0, etatBP1, etatBP2, etatPOT, etatIR0);
  delay(100);

  etatPOT = analogRead(POT);
  lcd.setCursor(0, 0);
  lcd.printf("POT: %4d", etatPOT);

  etatIR0 = analogRead(IR0);

  ledcWrite(PWM, 250);

  if (etatBP2 == LOW) {
    ledcWrite(PWM, 0);
  } else if (etatBP0 == LOW && etatBP1 == HIGH) {
    ledcWrite(PWM, 0);
    digitalWrite(PHASE, LOW);
    ledcWrite(PWM, map(etatPOT, 0, 4095, 0, 2047));
  } else if (etatBP1 == LOW && etatBP0 == HIGH) {
    ledcWrite(PWM, 0);
    digitalWrite(PHASE, HIGH);
    ledcWrite(PWM, map(etatPOT, 0, 4095, 0, 2047));
  } else {
    ledcWrite(PWM, 0);
  }

  long newPosition = encoder.getCount() / 2;
  Serial.println(newPosition);

  lcd.setCursor(0, 1);
  lcd.printf("E:%d IR:%4d", etat, etatIR0);

  switch (etat) {
    case 1:
      if (etatIR0 < 2000) {
        digitalWrite(PHASE, LOW);
        ledcWrite(PWM, 600);
      } else {
        ledcWrite(PWM, 0);
        encoder.setCount(0);
        pas = 1;
        etat = 2;
      }
      break;

    case 2:
      ledcWrite(PWM, 0);
      if (etatBP0 == LOW) {
        pas = 1;
        etat = 3;
      } else if (etatBP1 == LOW) {
        pas = 1;
        etat = 4;
      }
      break;

    case 3:
      if (newPosition < pas * 52) {
        digitalWrite(PHASE, LOW);
        ledcWrite(PWM, 600);
      } else {
        ledcWrite(PWM, 0);
        delay(1000);
        pas++;
        if (pas > 8) {
          etat = 2;
        }
      }
      break;

    case 4:
      if (newPosition > -pas * 52) {
        digitalWrite(PHASE, HIGH);
        ledcWrite(PWM, 600);
      } else {
        ledcWrite(PWM, 0);
        delay(1000);
        pas++;
        if (pas > 8) {
          etat = 2;
        }
      }
      break;
  }
}