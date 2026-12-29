# Catatan dan isi repo

## Catatan

- Antrean ada di RAM dan muat 50 kejadian. Listrik mati sebelum terkirim, catatannya hilang.
- Satu kejadian bisa tercatat dua kali kalau jawaban Google tidak sampai ke alat.
- `setInsecure()` berarti sertifikat server tidak diperiksa. Cukup untuk belajar, jangan untuk data penting.
- Alamat dan kunci ikut masuk ke dalam firmware. Kalau firmware-nya dirilis publik, simpan keduanya di memori alat.
- Beri tahu orang di sekitar alat bahwa tombolnya dicatat, dan jangan mencatat nama.

**Yang sudah diuji:** program langkah 1, 2, 3, dan 5 sudah dicoba di M5StickS3, sampai data masuk ke Google Sheets, termasuk saat server mati lalu hidup lagi. Versi ESP32 biasa baru diuji sampai kompilasi. Sensor cahaya asli belum dicoba.

Ini kode untuk video episode 13 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).

## Isi repo

| File | Isinya |
|---|---|
| `tutorial/` | program kecil untuk langkah 1, 2, dan 3 |
| `src/main.cpp` | program lengkap |
| `include/pin.h` | nomor pin |
| `include/lampu.h` | keputusan kapan lampu menyala |
| `include/catatan.h` | antrean kejadian |
| `include/secrets.h.contoh` | contoh isian Wi-Fi, alamat, dan kunci |
| `google-sheets/Kode.gs` | penerima data di Google Sheets |
| `test/` | unit test |
| `simulasi/` | data simulasi dan program pembuatnya |
