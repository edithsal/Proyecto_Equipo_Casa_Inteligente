#include <DHT.h>

#define pinRojo   13
#define pinVerde  12
#define pinAzul   14

#define DHTPIN 26
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

#define buzzer 27

const int freq = 5000;
const int resolucion = 8;

const int canalRojo  = 0;
const int canalVerde = 1;
const int canalAzul  = 2;

String comando = "";

unsigned long tiempoAnterior = 0;

void apagarTodo() {

  ledcWrite(canalRojo, 0);
  ledcWrite(canalVerde, 0);
  ledcWrite(canalAzul, 0);
}

void setup() {

  Serial.begin(115200);

  Serial.println("ESP32 INICIADO");

  dht.begin();

  pinMode(buzzer, OUTPUT);

  noTone(buzzer);

  ledcSetup(canalRojo, freq, resolucion);
  ledcSetup(canalVerde, freq, resolucion);
  ledcSetup(canalAzul, freq, resolucion);

  ledcAttachPin(pinRojo, canalRojo);
  ledcAttachPin(pinVerde, canalVerde);
  ledcAttachPin(pinAzul, canalAzul);

  apagarTodo();

  delay(3000);
}

void loop() {

  if (millis() - tiempoAnterior >= 5000) {

    tiempoAnterior = millis();

    float temperatura = dht.readTemperature();
    float humedad     = dht.readHumidity();

    Serial.print("Temperatura: ");
    Serial.println(temperatura);

    Serial.print("Humedad: ");
    Serial.println(humedad);

    if (isnan(temperatura) || isnan(humedad)) {

      Serial.println("ERROR DHT11");

      return;
    }

    Serial.print("{\"t\":");
    Serial.print(temperatura, 1);

    Serial.print(",\"h\":");
    Serial.print(humedad, 1);

    Serial.println("}");

    if (temperatura > 55) {

      for (int i = 0; i < 3; i++) {

        tone(buzzer, 3000);

        delay(120);

        noTone(buzzer);

        delay(120);
      }
    }
    else {

      noTone(buzzer);
    }
  }

  if (Serial.available()) {

    comando = Serial.readStringUntil('\n');

    comando.trim();

    if (comando == "encender") {

      ledcWrite(canalRojo, 255);
      ledcWrite(canalVerde, 255);
      ledcWrite(canalAzul, 255);
    }

    else if (comando == "apagar") {

      apagarTodo();
    }

    else if (comando == "rojo") {

      apagarTodo();

      ledcWrite(canalRojo, 255);
    }

    else if (comando == "verde") {

      apagarTodo();

      ledcWrite(canalVerde, 255);
    }

    else if (comando == "azul") {

      apagarTodo();

      ledcWrite(canalAzul, 255);
    }
  }
}

