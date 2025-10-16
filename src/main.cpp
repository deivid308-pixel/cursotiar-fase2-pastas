#include <Arduino.h>
#include "config.h"
#include "utils.h"
#include <DHT.h>

// ---------- Sensores ----------
DHT dht(PIN_DHT, DHT22);

// ---------- Estado ----------
float rainProb = 0.0f;     // 0..1 (definido via Serial: RAIN=0.xx)
int   humMin   = HUM_MIN_BASE;
float phMin    = PH_MIN_BASE, phMax = PH_MAX_BASE;

// Estados dos botões (INPUT_PULLUP -> LOW = pressionado)
bool nOn=false, pOn=false, kOn=false;

// ---------- Funções ----------
void applyNpkShift() {
  // Heurística didática: N acidifica (baixa pH alvo), K alcaliniza levemente, P equilibra (estreita a faixa)
  float bias = 0.0f;
  if (nOn) bias -= 0.3f;
  if (kOn) bias += 0.2f;
  if (pOn) {
    phMin = 6.2f; phMax = 7.0f;
  } else {
    phMin = PH_MIN_BASE + bias;
    phMax = PH_MAX_BASE + bias;
  }
}

void handleSerial() {
  String line;
  if (!readSerialLine(line)) return;

  line.trim(); line.toUpperCase();
  if (line.startsWith("RAIN=")) {
    rainProb = line.substring(5).toFloat();
    Serial.printf("[OK] RAIN=%.2f\n", rainProb);
  } else if (line.startsWith("TARGETHUM=")) {
    humMin = line.substring(10).toInt();
    Serial.printf("[OK] TARGETHUM=%d\n", humMin);
  } else if (line.startsWith("PHMIN=")) {
    phMin = line.substring(6).toFloat();
    Serial.printf("[OK] PHMIN=%.2f\n", phMin);
  } else if (line.startsWith("PHMAX=")) {
    phMax = line.substring(6).toFloat();
    Serial.printf("[OK] PHMAX=%.2f\n", phMax);
  } else if (line.startsWith("STATUS?")) {
    Serial.println("[STATUS] ok");
  } else {
    Serial.printf("[WARN] Comando desconhecido: %s\n", line.c_str());
  }
}

unsigned long lastPrint=0, lastLogic=0;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("FarmTech - Irrigacao Inteligente (ESP32)");

  pinMode(PIN_RELAY, OUTPUT); digitalWrite(PIN_RELAY, LOW); // LOW=desligado
  pinMode(PIN_BTN_N, INPUT_PULLUP);
  pinMode(PIN_BTN_P, INPUT_PULLUP);
  pinMode(PIN_BTN_K, INPUT_PULLUP);

  dht.begin();
}

void loop() {
  handleSerial();

  // Le botões (INPUT_PULLUP)
  nOn = (digitalRead(PIN_BTN_N) == LOW);
  pOn = (digitalRead(PIN_BTN_P) == LOW);
  kOn = (digitalRead(PIN_BTN_K) == LOW);

  applyNpkShift();

  // Le DHT22 (umidade do ar como proxy de solo)
  float h = dht.readHumidity();
  if (isnan(h)) {
    h = dht.readHumidity();
  }

  // Le LDR -> pH
  int   adc = analogRead(PIN_LDR);
  float ph  = adcToPh(adc);

  // ---- Regra de decisão (a cada 500 ms) ----
  if (millis() - lastLogic > 500) {
    lastLogic = millis();

    bool humOk = (!isnan(h) && (h < humMin));
    bool phOk  = (ph >= (phMin - PH_TOL) && ph <= (phMax + PH_TOL));
    bool rainOK = (rainProb < 0.5f); // suspende irrigação se chance chuva >= 50%

    bool irrigate = humOk && phOk && rainOK;

    digitalWrite(PIN_RELAY, irrigate ? HIGH : LOW);
  }

  // ---- Log (a cada 2 s) ----
  if (millis() - lastPrint > 2000) {
    lastPrint = millis();
    Serial.printf("N:%d P:%d K:%d | HUM:%s | pH: %.2f [%.2f..%.2f] | rain=%.2f | RELAY=%s\n",
      nOn, pOn, kOn,
      isnan(h) ? "NaN" : String(h,1).c_str(),
      ph, phMin, phMax, rainProb,
      digitalRead(PIN_RELAY) ? "ON" : "OFF");
  }
}