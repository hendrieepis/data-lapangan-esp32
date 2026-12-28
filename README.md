# Data lapangan ESP32

Contoh kode episode 13 seri *Belajar GitHub*: lampu taman yang mencatat kejadian di lapangan, lalu mengirimnya ke Google Sheets.

Satu kejadian menjadi satu baris:

| waktu | alat | versi | kejadian | nilai |
|---|---|---|---|---|
| 02 Nov 05.08 | taman-01 | v1.2 | tombol | 1 |

| Kejadian | Pertanyaannya | Nilai |
|---|---|---|
| `tombol` | Jadwalnya sudah pas? | 1 = dinyalakan, 0 = dimatikan |
| `cahaya` | Sensornya masih sehat? | angka sensor, sekali sehari jam 12 siang |
| `hidup` | Alatnya sering mati sendiri? | sebab menyala, misalnya 1 = listrik baru masuk, 3 = dimulai ulang oleh program |

### Alatnya sering mati sendiri?

Waktu mati, alat tidak bisa mencatat. Yang dicatat adalah saat dia menyala lagi, beserta sebabnya dari `esp_reset_reason()`:

| Nilai | Artinya | Cara mencobanya di meja |
|---|---|---|
| 1 | listrik baru masuk | cabut USB, lalu colok lagi |
| 3 | dimulai ulang oleh program | panggil `ESP.restart()` |
| 4 | program crash | panggil `abort()` |
| 5, 6, 7 | watchdog, program macet | |
| 9 | tegangan turun | turunkan tegangan pelan-pelan dengan power supply yang bisa diatur |

Banyak baris `hidup` padahal tidak ada yang mencabut listrik berarti alatnya sering mati sendiri. Kejadiannya baru dicatat setelah alat mendapat jam dari internet, jadi bisa ada yang terlewat.

## 1. Siapkan Google Sheets

1. Buat Google Sheets baru. Baris pertama: `waktu`, `alat`, `versi`, `kejadian`, `nilai`.
2. Klik **Extensions**, **Apps Script**, hapus isi lamanya, tempel isi [`google-sheets/Kode.gs`](google-sheets/Kode.gs).
3. Ganti `KUNCI` dengan kata acak buatan sendiri, lalu klik simpan.
4. Klik **Deploy**, **New deployment**, pilih **Web app**. *Execute as*: **Me**. *Who has access*: **Anyone**.
5. Salin alamat yang berakhiran `/exec`.

Kalau `Kode.gs` diubah lagi, buat versi baru lewat **Deploy**, **Manage deployments**. Menyimpan saja tidak cukup.

## 2. Isi alamat dan kunci

```
cp include/secrets.h.contoh include/secrets.h
```

Isi `ALAMAT` dan `KUNCI` di `secrets.h`. File itu sudah ada di `.gitignore`, jadi tidak ikut ke GitHub.

## 3. Simpan Wi-Fi di alat

Program ini memakai Wi-Fi yang tersimpan di ESP32. Kalau belum pernah, upload dulu program kecil ini sekali saja, dan jangan di-commit:

```cpp
#include <WiFi.h>
void setup() { WiFi.begin("nama-wifi", "password"); }
void loop() {}
```

## 4. Upload

```
pio run -e lampu -t upload
pio device monitor
```

Pin bawaan: lampu 5, tombol 4 (ke GND), sensor cahaya 34. Untuk M5StickS3 pakai `-e m5sticks3`.

## 5. Unit test

```
pio test -e laptop
```

Coba juga ganti `jam < 5` menjadi `jam < 6` di `include/lampu.h`. Uji `jam_5_mati` akan gagal. Itu benar: permintaannya berubah, jadi ujinya diganti dulu.

## Tentang `simulasi/`

`data.csv` adalah **data simulasi**, dibuat oleh `buat_data.py` supaya polanya gampang dilihat. Bukan hasil pengukuran di taman sungguhan.

## Yang perlu diketahui

- Antrean ada di RAM dan muat 50 kejadian. Listrik mati sebelum terkirim, catatannya hilang.
- Satu kejadian bisa tercatat dua kali kalau jawaban Google tidak sampai ke alat.
- `setInsecure()` berarti sertifikat server tidak diperiksa. Cukup untuk belajar, jangan untuk data penting.
- Google menjawab lewat alamat kedua (kode 302), jadi `kirim()` mengambil jawabannya dengan permintaan baru.
- `secrets.h` ikut masuk ke dalam firmware. Kalau firmware-nya dirilis publik, simpan alamat dan kunci di memori alat.
- Beri tahu orang di sekitar alat bahwa tombolnya dicatat, dan jangan mencatat nama.

## Yang sudah dicoba

Pengiriman tombol dan `hidup` dicoba di M5StickS3 sampai masuk ke Google Sheets, termasuk saat server mati lalu hidup lagi. Untuk ESP32 biasa baru dikompilasi. Sensor cahaya asli belum dicoba.
