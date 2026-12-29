# Data lapangan ESP32 ke Google Sheets

![Data lapangan ESP32 ke Google Sheets](docs/gambar/data-lapangan.png)

Lampu taman mencatat kapan tombolnya ditekan, lalu mengirim catatannya ke Google Sheets. Wi-Fi putus? Catatannya menunggu dulu. Dari datanya kita tahu apa yang perlu diperbaiki di versi berikutnya.

**Tutorial lengkap: https://hendrieepis.github.io/data-lapangan-esp32/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

1. Salin `include/secrets.h.contoh` menjadi `include/secrets.h`, lalu isi Wi-Fi, alamat, dan kunci.
2. Pasang [`google-sheets/Kode.gs`](google-sheets/Kode.gs) di Apps Script.
3. Simpan Wi-Fi di alat: `pio run -e langkah3 -t upload`.
4. Pasang program lengkapnya: `pio run -e lampu -t upload`.

Baru pertama kali? Ikuti [langkah demi langkah](https://hendrieepis.github.io/data-lapangan-esp32/langkah/), lengkap dengan gambar.

Video: episode 13 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
