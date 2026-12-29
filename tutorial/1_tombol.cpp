// Langkah 1: tombol membalik lampu. Belum ada Wi-Fi, belum ada catatan.
#include <Arduino.h>
#include "pin.h"

bool menyala = false;
bool tadi = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LAMPU, OUTPUT);
  pinMode(PIN_TOMBOL, INPUT_PULLUP);   // tidak ditekan = HIGH
}

void loop() {
  bool sekarang = digitalRead(PIN_TOMBOL);
  if (tadi == HIGH && sekarang == LOW) {   // baru saja ditekan
    menyala = !menyala;
    digitalWrite(PIN_LAMPU, menyala);
    Serial.println(menyala ? "Lampu menyala" : "Lampu mati");
  }
  tadi = sekarang;
  delay(50);   // supaya satu tekanan tidak terbaca dua kali
}
