#include <Arduino.h>
#include <ESP32Encoder.h>

ESP32Encoder codeur;
portMUX_TYPE muxCodeur = portMUX_INITIALIZER_UNLOCKED;
int64_t comptesPrec = 0;
float vitesseTrMin = 0.0f;

void vTaskVitesse(void *pvParameters)
{
  TickType_t xLastWakeTime = xTaskGetTickCount();
  while (1)
  {
    int64_t comptes;
    portENTER_CRITICAL(&muxCodeur);
    comptes = codeur.getCount();
    portEXIT_CRITICAL(&muxCodeur);

    int64_t delta = comptes - comptesPrec;
    comptesPrec = comptes;
    vitesseTrMin = 60.0f * (float)delta / (833.0f * 0.02f);

    vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(20));
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(26, OUTPUT);
  pinMode(25, OUTPUT);
  digitalWrite(25, HIGH);
  digitalWrite(26, HIGH);
  ledcAttach(27, 25000, 11);
  ledcWrite(27, 1024);

  codeur.attachFullQuad(23, 19);
  codeur.clearCount();
  xTaskCreate(vTaskVitesse, "Vitesse", 4096, NULL, 2, NULL);
}

void loop()
{
  float w;
  portENTER_CRITICAL(&muxCodeur);
  w = vitesseTrMin;
  portEXIT_CRITICAL(&muxCodeur);

  Serial.printf("N=%lld | w=%.2f tr/min\n", codeur.getCount(), w);
  delay(200);
}