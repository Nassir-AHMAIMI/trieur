#include <Arduino.h>

void vTaskPeriodique(void *pvParameters)
{
  TickType_t xLastWakeTime;
  xLastWakeTime = xTaskGetTickCount();
  while (1)
  {
    //digitalWrite(32, !digitalRead(32));
    for (int j = 0; j < 7; j++)
    {
      Serial.printf("A repeter\n");
    }
    vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(10));
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(32, OUTPUT);
  xTaskCreate(vTaskPeriodique, "Vitesse", 8192, NULL, 2, NULL);
}

int i=0;

void loop()
{
   digitalWrite(32, !digitalRead(32));
  for (int j = 0; j < 7; j++)
  {
    Serial.printf("i=%d\n", i++);
  }
  delay(10);
}



/*#include <Arduino.h>

#include "ESP32Encoder.h"

const int PIN_PWM = 27; // ENABLE
const int PIN_SGN = 26; // PHASE
const int PIN_ON = 25; // /SLEEP
const int PWM_FREQ = 25000; // 25 kHz
const int PWM_RES = 11; // rapport cyclique : 0..2047
const int PIN_ENC_A = 23; // ENCODER_A (IO23)
const int PIN_ENC_B = 19; // ENCODER_B (IO19)

ESP32Encoder encoder;

void vTaskPeriodique(void *pvParameters)
{
 TickType_t xLastWakeTime;
 // Lecture du nombre de ticks au démarrage de la tache
 xLastWakeTime = xTaskGetTickCount();
 while (1)
 {
 // ---- travail periodique : mesure, calcul, commande ----
 Serial.printf("A repeter\n");
 // Endort la tache jusqu'a la prochaine echeance.
 // La periode est ici de 20 ms (50 Hz).
 vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100));
 }
}


void setup() {

Serial.begin(115200);
Serial.printf("Initialisations\n");

encoder.attachFullQuad(PIN_ENC_A, PIN_ENC_B); // 4 comptes par periode
encoder.clearCount(); // zero = position initiale

xTaskCreate(vTaskPeriodique, "Vitesse", 8192, NULL, 2, NULL);

pinMode(PIN_SGN, OUTPUT);
pinMode(PIN_ON, OUTPUT);
digitalWrite(PIN_ON, LOW); // hacheur désactivé au repos
if (!ledcAttach(PIN_PWM, PWM_FREQ, PWM_RES)) {
Serial.printf("Erreur ledcAttach : vérifier broche / fréquence / résolution\n");
}
ledcWrite(PIN_PWM, 0);
}

void moteurOn()
{
digitalWrite(PIN_ON, HIGH);
ledcWrite(PIN_PWM, 0);
}

void moteurOff()
{
digitalWrite(PIN_ON, LOW);
ledcWrite(PIN_PWM, 0);
}

void moteurCommande(bool sens, int duty) { // duty = 0..2047
digitalWrite(PIN_SGN, sens);
ledcWrite(PIN_PWM, constrain(duty, 0, 2047)); // vérification de la plage de duty
}

void loop() {

  moteurOn();
  moteurCommande(true, 1024); // sens direct, rapport cyclique 50%
  int64_t n = encoder.getCount(); // compteur 64 bits signé
  Serial.printf("N=%lld\n", n);
  delay(100); // temporisation entre mesures

}*/