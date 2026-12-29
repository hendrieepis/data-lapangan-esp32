// Langkah 3: simpan Wi-Fi di memori alat, lalu ambil jam dari internet.
// Cukup dijalankan sekali. Program utama memakai WiFi.begin() kosong.
#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

#ifndef WIFI_NAMA
#error "Isi WIFI_NAMA dan WIFI_SANDI di include/secrets.h"
#endif

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_NAMA, WIFI_SANDI);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Menunggu Wi-Fi...");
    delay(1000);
  }
  Serial.println("Wi-Fi tersimpan");
  configTzTime("WIB-7", "pool.ntp.org");   // WITA: "WITA-8", WIT: "WIT-9"
}

void loop() {
  struct tm w;
  if (getLocalTime(&w)) Serial.printf("Sekarang jam %02d:%02d\n", w.tm_hour, w.tm_min);
  else Serial.println("Jam belum didapat");
  delay(5000);
}
