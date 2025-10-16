
#pragma once

static const float PH_MIN_BASE = 6.0f;
static const float PH_MAX_BASE = 7.2f;
static const float PH_TOL      = 0.3f;

static const int   HUM_MIN_BASE = 40;  // %

static const int PIN_DHT   = 27;
static const int PIN_LDR   = 34; // ADC1
static const int PIN_RELAY = 23; // saída
static const int PIN_BTN_N = 14; // pullup
static const int PIN_BTN_P = 12;
static const int PIN_BTN_K = 13;

inline float adcToPh(int adc) {
  float ph = (adc / 4095.0f) * 14.0f;
  if (ph < 0) ph = 0; if (ph > 14) ph = 14;
  return ph;
}
