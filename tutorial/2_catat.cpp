// Langkah 2: sama seperti langkah 1, ditambah catatan di antrean.
#include <Arduino.h>
#include "pin.h"
#include "catatan.h"

bool menyala = false;
bool tadi = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LAMPU, OUTPUT);
  pinMode(PIN_TOMBOL, INPUT_PULLUP);
}

void loop() {
  bool sekarang = digitalRead(PIN_TOMBOL);
  if (tadi == HIGH && sekarang == LOW) {
    menyala = !menyala;
    digitalWrite(PIN_LAMPU, menyala);

    catat(millis() / 1000, "tombol", menyala);   // belum ada jam, pakai detik sejak menyala

    Kejadian k = antre[jumlah - 1];              // yang baru saja dicatat
    Serial.printf("detik %ld, %s, %d | antrean: %d\n", k.waktu, k.apa, k.nilai, jumlah);
  }
  tadi = sekarang;
  delay(50);
}
