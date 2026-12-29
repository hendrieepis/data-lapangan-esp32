# Kalau ada masalah

## Kalau tidak berhasil

| Yang muncul di monitor | Kemungkinannya |
|---|---|
| tidak ada baris `kirim` sama sekali | Wi-Fi belum tersambung atau jam belum didapat. Ulangi langkah 3. |
| `gagal (200)`, `(401)`, atau `(403)` | kuncinya beda, atau aksesnya belum **Anyone**. Ulangi 4f. |
| `gagal (-1)` atau angka minus lain | internetnya putus, atau alamatnya salah |
| `gagal (404)` | alamatnya salah salin, atau deployment-nya sudah dihapus |

Program sudah terpasang tapi tidak jalan, dan monitor menulis `waiting for download`? Board-nya masih di mode download. Tekan tombol reset sekali.

ESP32-S3 dengan monitor kosong? Di `platformio.ini` bagian `[alat]`, ubah menjadi `build_flags = -DARDUINO_USB_CDC_ON_BOOT=1`.

## Alatnya sering mati sendiri?

Waktu mati, alat tidak bisa mencatat. Yang dicatat adalah saat dia menyala lagi, beserta sebabnya dari `esp_reset_reason()`:

| Nilai | Artinya | Cara mencobanya di meja |
|---|---|---|
| 1 | listrik baru masuk | cabut USB, lalu colok lagi |
| 3 | dimulai ulang oleh program | panggil `ESP.restart()` |
| 4 | program crash | panggil `abort()` |
| 5, 6, 7 | watchdog, program macet | |
| 9 | tegangan turun | turunkan tegangan pelan-pelan dengan power supply yang bisa diatur |

Banyak baris `hidup` padahal tidak ada yang mencabut listrik berarti alatnya sering mati sendiri. Kejadiannya baru dicatat setelah alat mendapat jam dari internet, jadi bisa ada yang terlewat.
