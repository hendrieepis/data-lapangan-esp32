// Antrean kejadian. Dicatat dulu di sini, baru dikirim kalau Wi-Fi ada.
// Isinya di RAM: kalau listrik mati sebelum terkirim, catatannya hilang.
#pragma once

struct Kejadian {
  long waktu;        // detik sejak 1970
  const char* apa;   // "tombol", "cahaya", atau "hidup"
  int nilai;
};

const int MUAT = 50;
static Kejadian antre[MUAT];
static int jumlah = 0;

inline void buangTerlama() {
  if (jumlah == 0) return;
  for (int i = 1; i < jumlah; i++) antre[i - 1] = antre[i];
  jumlah--;
}

inline void catat(long waktu, const char* apa, int nilai) {
  if (jumlah == MUAT) buangTerlama();   // penuh: yang paling lama mengalah
  antre[jumlah++] = {waktu, apa, nilai};
}
