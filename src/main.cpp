#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "lampu.h"
#include "catatan.h"
#include "secrets.h"

// Sesuaikan dengan rangkaian kalian, atau isi lewat build_flags.
#ifndef PIN_LAMPU
#define PIN_LAMPU 5
#define PIN_TOMBOL 4
#define PIN_CAHAYA 34
#endif
#ifndef JAM_CAHAYA
#define JAM_CAHAYA 12
#endif
const int LAMPU = PIN_LAMPU, TOMBOL = PIN_TOMBOL, CAHAYA = PIN_CAHAYA;
const char* ALAT = "taman-01";

volatile int tekanan = 0;   // ditambah oleh jagaTombol()
int sudahDicatat = 0;
bool dibalik = false, jadwalLama = false, sudahHidup = false;
int hariCahaya = -1;
unsigned long cobaLagi = 0;

// Jalan terpisah dari loop(), supaya tombol tetap dihitung
// walaupun loop() sedang sibuk mengirim data.
void jagaTombol(void*) {
  bool tertekan = false;
  int beda = 0;
  for (;;) {
    bool sekarang = digitalRead(TOMBOL) == LOW;
    beda = sekarang != tertekan ? beda + 1 : 0;
    if (beda == 3) {              // 30 ms tidak goyang, baru dipercaya
      tertekan = sekarang;
      beda = 0;
      if (tertekan) tekanan = tekanan + 1;
    }
    delay(10);
  }
}

bool kirim(const Kejadian& k) {
  WiFiClientSecure aman;
  aman.setInsecure();   // contoh belajar: sertifikatnya tidak diperiksa
  String jawaban, tujuan;
  int kode;
  {
    HTTPClient http;
    http.setTimeout(15000);   // Google kadang lambat menjawab
    http.begin(aman, ALAMAT);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    kode = http.POST(String("kunci=") + KUNCI + "&waktu=" + k.waktu + "&alat=" + ALAT +
                     "&versi=" + VERSI + "&kejadian=" + k.apa + "&nilai=" + k.nilai);
    tujuan = http.getLocation();
    http.end();
  }
  if (kode == 302) {          // Google menaruh jawabannya di alamat lain
    HTTPClient http;
    http.setTimeout(15000);
    http.begin(aman, tujuan);
    kode = http.GET();
    if (kode == 200) jawaban = http.getString();
    http.end();
  }
  bool ok = jawaban == "ok";
  Serial.printf("kirim %s: %s (%d), sisa antrean %d\n", k.apa, ok ? "ok" : "gagal", kode, jumlah - ok);
  return ok;
}

void setup() {
  Serial.begin(115200);
  pinMode(LAMPU, OUTPUT);
  pinMode(TOMBOL, INPUT_PULLUP);
  xTaskCreate(jagaTombol, "tombol", 2048, nullptr, 2, nullptr);
  WiFi.begin();                            // memakai Wi-Fi yang tersimpan di alat
  configTzTime("WIB-7", "pool.ntp.org");
}

void loop() {
  time_t t = time(nullptr);
  if (t < 1700000000) return delay(200);   // jamnya belum didapat
  struct tm w;
  localtime_r(&t, &w);

  if (!sudahHidup) {
    sudahHidup = true;
    catat(t, "hidup", esp_reset_reason());   // sebabnya menyala ulang
  }

  bool jadwal = harusMenyala(w.tm_hour);
  if (jadwal != jadwalLama) dibalik = false;   // ganti jadwal, tombol dilupakan
  jadwalLama = jadwal;

  while (sudahDicatat != tekanan) {
    sudahDicatat++;
    dibalik = !dibalik;
    catat(t, "tombol", jadwal != dibalik);     // 1 = dinyalakan, 0 = dimatikan
  }
  digitalWrite(LAMPU, jadwal != dibalik);

  if (w.tm_hour == JAM_CAHAYA && hariCahaya != w.tm_yday) {
    hariCahaya = w.tm_yday;
    catat(t, "cahaya", analogRead(CAHAYA));    // sekali sehari, tengah hari
  }

  if (jumlah > 0 && WiFi.status() == WL_CONNECTED && (long)(millis() - cobaLagi) >= 0) {
    if (kirim(antre[0])) buangTerlama();       // dibuang hanya kalau sudah sampai
    else cobaLagi = millis() + 60000;          // gagal: coba lagi semenit kemudian
  }
  delay(50);
}
