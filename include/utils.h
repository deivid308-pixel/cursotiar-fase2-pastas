#pragma once
#include <Arduino.h>

// Lê uma linha do Serial (terminadores: \n ou \r). Retorna true quando uma linha completa é capturada.
inline bool readSerialLine(String& out) {
  static String buf;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (buf.length()) { out = buf; buf = ""; return true; }
    } else {
      buf += c;
    }
  }
  return false;
}