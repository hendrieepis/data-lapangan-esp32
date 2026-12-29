# Semua uji lolos. Kok penggunanya masih kesal?

![Penjaga taman menekan tombol lampu jam 05.10](gambar/data-lapangan.png)

Lampu taman ini sudah betul. Unit test-nya hijau semua. Jam 5 pagi mati, persis seperti permintaan.

Tapi hampir tiap pagi, sekitar jam **05.10**, ada yang menekan tombolnya. Lampunya dinyalakan lagi.

Tidak ada yang protes. Tidak ada yang melapor. Kita yang membuatnya malah tidak tahu apa-apa. Padahal alatnya tahu, cuma belum pernah kita suruh cerita.

## Kenapa ini menarik?

- **Alatnya yang melapor.** Kalian tidak perlu menunggui taman.
- **Datanya masuk ke Google Sheets.** Gratis, bisa dibuka di HP, dan langsung bisa dihitung.
- **Wi-Fi putus? Catatannya menunggu dulu**, lalu dikirim setelah tersambung.
- **Kalian tahu versi berikutnya harus mengubah apa**, bukan menebak.

## Masalahnya: yang salah bukan programnya

Unit test membandingkan program dengan **permintaan**. Itu sudah lolos.

Tapi siapa yang mengecek permintaannya? Waktu ditulis, semua mengira jam 5 sudah terang. Ternyata masih gelap. Yang tahu jawabannya cuma lapangan.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Menunggu ada yang mengeluh | tidak perlu dibuat | kebanyakan orang diam saja, atau berhenti memakai |
| Bertanya ke pengguna | tahu alasannya | orang sering lupa jam dan jumlahnya |
| Serial Monitor | langsung terlihat | laptopnya harus menempel terus di alat |
| Platform IoT dengan dashboard | grafiknya sudah jadi | perlu belajar platformnya, dan ada batas pemakaian gratis |
| Kirim semua data tiap detik | lengkap | sehari 86.400 baris. Siapa yang mau baca? |

Bertanya ke orangnya tetap penting. Nanti di langkah 7 kita juga melakukannya.

## Idenya: catat yang perlu, kirim kalau bisa

```mermaid
flowchart TD
  A["Tombol ditekan jam 05.10"] --> B["Dicatat di antrean"]
  B -->|Wi-Fi ada| C["Dikirim ke Google Sheets"]
  B -->|Wi-Fi putus| D["Tunggu semenit, coba lagi"]
  D --> B
  C --> E["Dihitung: 11 dari 14 hari"]
  E --> F["Versi baru: menyala sampai jam 6"]
```

Mulainya dari **pertanyaan**, bukan dari data: jadwalnya sudah pas? Dari situ baru ketahuan yang perlu dicatat cuma waktu tombol ditekan.

## Yang disiapkan

- Board ESP32 dan kabel USB
- 1 LED, 1 resistor 220 ohm, 1 tombol, breadboard, dan kabel jumper
- VS Code dengan ekstensi PlatformIO
- Akun Google
- Wi-Fi 2,4 GHz. ESP32 biasa tidak bisa memakai 5 GHz.

## Tutorial: dari tombol sampai versi baru

Kita mulai dari program paling sederhana, lalu menambah satu hal di tiap langkah. Jangan lanjut sebelum langkah yang sekarang berhasil.

| Langkah | Yang dikerjakan | Tandanya berhasil |
|---|---|---|
| 1 | Tombol menyalakan lampu | muncul `Lampu menyala` |
| 2 | Tekanan tombol dicatat di antrean | muncul `antrean: 1` |
| 3 | Simpan Wi-Fi di alat | muncul `Wi-Fi tersimpan` dan jam yang benar |
| 4 | Siapkan Google Sheets | percobaan dari laptop dijawab `ok` |
| 5 | Alat mengirim sendiri | baris baru muncul di Google Sheets |
| 6 | Wi-Fi sengaja diputus | datanya tetap sampai |
| 7 | Baca data, lalu buat versi baru | 8 unit test lolos |

### Langkah 0: ambil kodenya dan rangkai

```bash
git clone https://github.com/hendrieepis/data-lapangan-esp32.git
cd data-lapangan-esp32
```

Belum pernah pakai Git? Klik **Code**, **Download ZIP**, lalu ekstrak. Buka foldernya di VS Code.

Rangkaiannya:

| Dari | Ke |
|---|---|
| GPIO 5 | resistor 220 ohm, lalu kaki panjang LED |
| kaki pendek LED | GND |
| GPIO 4 | salah satu kaki tombol |
| kaki tombol yang satunya | GND |

Pin-nya beda? Ganti di `include/pin.h`. Board-nya bukan ESP32 biasa? Ganti `board` di `platformio.ini`, bagian `[alat]`. Cukup sekali, semua langkah ikut.

Semua perintah di bawah diketik di **terminal PlatformIO**: klik ikon PlatformIO di kiri, lalu **Quick Access**, **Miscellaneous**, **New Terminal**.

### Langkah 1: tombol menyalakan lampu

Belum ada Wi-Fi. Kita pastikan dulu rangkaiannya benar.

```bash
pio run -e langkah1 -t upload
pio device monitor
```

Tekan tombolnya beberapa kali. LED menyala dan mati bergantian, dan muncul:

```
Lampu menyala
Lampu mati
Lampu menyala
```

Tekan **Ctrl+C** untuk keluar dari monitor sebelum upload berikutnya.

Tulisannya muncul tapi LED-nya diam? LED-nya mungkin terbalik. Tidak muncul apa-apa? Periksa kabel tombol ke GPIO 4 dan GND.

### Langkah 2: catat, jangan langsung kirim

```bash
pio run -e langkah2 -t upload
pio device monitor
```

Tekan tombolnya tiga kali:

```
detik 4, tombol, 1 | antrean: 1
detik 8, tombol, 0 | antrean: 2
detik 12, tombol, 1 | antrean: 3
```

Angka `1` artinya lampu dinyalakan, `0` artinya dimatikan. Bedanya dengan langkah 1 cuma satu baris:

```cpp
catat(millis() / 1000, "tombol", menyala);
```

Antreannya bertambah terus karena belum ada yang mengirim. Kenapa tidak langsung dikirim? Karena Wi-Fi bisa putus. Kalau dicatat dulu, datanya masih ada.

### Langkah 3: simpan Wi-Fi di alat

1. Salin file contohnya:

   ```bash
   cp include/secrets.h.contoh include/secrets.h
   ```

2. Buka `include/secrets.h`, lalu isi `WIFI_NAMA` dan `WIFI_SANDI`. Yang lain biarkan dulu.
3. Upload:

   ```bash
   pio run -e langkah3 -t upload
   pio device monitor
   ```

Hasilnya:

```
Menunggu Wi-Fi...
Wi-Fi tersimpan
Sekarang jam 14:25
```

Cocokkan jamnya dengan jam kalian. Di luar WIB? Ganti `"WIB-7"` menjadi `"WITA-8"` atau `"WIT-9"`, di `tutorial/3_wifi.cpp` dan `src/main.cpp`.

Terus `Menunggu Wi-Fi...`? Periksa nama dan password-nya, huruf besar dan kecil berpengaruh.

`secrets.h` sudah ada di `.gitignore`, jadi tidak ikut ke GitHub. Mulai sekarang jangan pakai **Erase Flash**, karena Wi-Fi yang tersimpan ikut terhapus.

### Langkah 4: siapkan Google Sheets

**4a. Buat tabelnya.** Buka [sheets.new](https://sheets.new), beri nama `Data Lampu Taman`, lalu isi baris pertama:

| A | B | C | D | E |
|---|---|---|---|---|
| waktu | alat | versi | kejadian | nilai |

**4b. Buka Apps Script.** Klik **Extensions**, lalu **Apps Script**.

<img src="gambar/1-apps-script.png" width="380" alt="Menu Extensions, lalu Apps Script">

**4c. Tempel kodenya.** Hapus semua isi yang ada, lalu tempel isi [`google-sheets/Kode.gs`](google-sheets/Kode.gs).

<img src="gambar/2-tempel.png" width="700" alt="Editor Apps Script, tempel kode di bagian kanan">

Di baris `const KUNCI`, ganti tulisannya dengan kata acak buatan sendiri. Pakai huruf dan angka saja, tanpa spasi. Setelah itu klik ikon simpan.

**4d. Pasang.** Klik **Deploy**, lalu **New deployment**.

<img src="gambar/3-deploy.png" width="260" alt="Menu Deploy, lalu New deployment">

1. Klik ikon gerigi di sebelah *Select type*, pilih **Web app**.
2. *Execute as*: **Me**.
3. *Who has access*: **Anyone**. Bukan *Anyone with Google account*, karena ESP32 tidak bisa login.
4. Klik **Deploy**, lalu **Authorize access** dan pilih akun kalian.
5. Muncul *Google hasn't verified this app*? Itu wajar, karena programnya buatan kalian sendiri. Klik **Advanced**, lalu **Go to ... (unsafe)**, lalu **Allow**.
6. Salin **Web app URL**, yang berakhiran `/exec`.

**4e. Isi alamat dan kunci.** Di `include/secrets.h`, isi `ALAMAT` dengan alamat tadi dan `KUNCI` dengan kata acak yang sama.

**4f. Coba dari laptop dulu.** Jadi kalau nanti ada masalah, kalian tahu salahnya di Google atau di alat. Ganti `ALAMAT` dan `KUNCI`, lalu jalankan dalam satu baris:

```bash
curl -L -d "kunci=KUNCI&waktu=1790000000&alat=laptop&versi=coba&kejadian=tes&nilai=1" "ALAMAT"
```

Di Windows, tulis `curl.exe`, bukan `curl`.

| Jawabannya | Artinya |
|---|---|
| `ok` | berhasil, ada satu baris baru di Google Sheets. Hapus saja barisnya. |
| `ditolak` | kuncinya beda dengan yang di Apps Script |
| halaman HTML panjang | aksesnya belum **Anyone**, atau alamatnya salah salin |

Mengubah `Kode.gs` lagi? Menyimpan saja tidak cukup. Klik **Deploy**, **Manage deployments**, ikon pensil, lalu di *Version* pilih **New version** dan klik **Deploy**. Alamatnya tetap sama.

### Langkah 5: alat mengirim sendiri

Sekarang program lengkapnya, `src/main.cpp`:

```bash
pio run -e lampu -t upload
pio device monitor
```

Tunggu beberapa detik, lalu tekan tombolnya sekali:

```
kirim hidup: ok (200), sisa antrean 0
kirim tombol: ok (200), sisa antrean 0
```

Mencobanya antara jam 6 sore dan jam 5 pagi? Lampunya sudah menyala sesuai jadwal, jadi tekanan pertama mematikannya dan nilainya `0`.

Buka Google Sheets. Barisnya sudah masuk:

| waktu | alat | versi | kejadian | nilai |
|---|---|---|---|---|
| 29/12/2026 14:30 | taman-01 | v1.2 | hidup | 1 |
| 29/12/2026 14:31 | taman-01 | v1.2 | tombol | 1 |

Kolom waktu cuma menampilkan tanggal? Pilih kolom A, lalu **Format**, **Number**, **Date time**. Jamnya beda? Samakan zona waktunya di **File**, **Settings**.

Tiga kejadian yang dicatat, dan pertanyaan yang dijawabnya:

| Kejadian | Pertanyaannya | Nilai |
|---|---|---|
| `tombol` | Jadwalnya sudah pas? | 1 = dinyalakan, 0 = dimatikan |
| `cahaya` | Sensornya masih sehat? | angka sensor, sekali sehari jam 12 siang |
| `hidup` | Alatnya sering mati sendiri? | sebab menyala, lihat [tabelnya](#alatnya-sering-mati-sendiri) |

Belum memasang sensor cahaya? Abaikan baris `cahaya`, angkanya tidak ada artinya.

### Langkah 6: sengaja putuskan Wi-Fi

1. Matikan hotspot atau router. USB tetap terpasang.
2. Tekan tombolnya tiga kali, lalu catat jamnya.
3. Tunggu dua menit, lalu nyalakan lagi Wi-Fi-nya.

Setelah tersambung, ketiga barisnya masuk ke Google Sheets. Perhatikan kolom waktunya: yang tercatat jam tombol **ditekan**, bukan jam data dikirim. Itulah gunanya antrean.

Yang membuatnya aman cuma baris ini di `src/main.cpp`:

```cpp
if (kirim(antre[0])) buangTerlama();
```

Dibuang hanya kalau sudah sampai. Kalau gagal, semenit lagi dicoba.

### Langkah 7: dari data ke versi baru

**7a. Pakai data contoh.** Mengumpulkan data sendiri butuh dua minggu, jadi untuk latihan pakai [`simulasi/data.csv`](simulasi/data.csv). Ini **data simulasi**, bukan dari taman sungguhan. Buat Google Sheets baru, lalu **File**, **Import**, **Upload**.

**7b. Hitung.** Di sel kosong, ketik:

```
=COUNTIFS(C:C,"v1.2",D:D,"tombol",E:E,1)
```

Hasilnya `11`. Dari 14 hari yang diamati, 11 hari lampunya dinyalakan lagi, semuanya sekitar jam 5 pagi. Muncul *error*? Ganti koma dengan titik koma.

**7c. Tanya orangnya.** Data cuma bilang *apa*, bukan *kenapa*. Di cerita ini, penjaga taman menyapu mulai jam 5 dan masih gelap. Jadi permintaannya berubah: lampu menyala sampai jam 6.

**7d. Tulis Issue** di GitHub: datanya apa, sebabnya apa, usulnya apa.

**7e. Ganti unit test dulu.** Di `test/test_lampu/test_lampu.cpp`, ganti fungsi `jam_5_mati` dengan dua fungsi ini:

```cpp
void jam_5_menyala()  { TEST_ASSERT_TRUE(harusMenyala(5)); }
void jam_6_mati()     { TEST_ASSERT_FALSE(harusMenyala(6)); }
```

Di bagian bawah, ganti `RUN_TEST(jam_5_mati);` dengan:

```cpp
RUN_TEST(jam_5_menyala);
RUN_TEST(jam_6_mati);
```

Jalankan di laptop. Alatnya tidak perlu dicolok:

```bash
pio test -e laptop
```

```
jam_5_menyala: Expected TRUE Was FALSE	[FAILED]
8 test cases: 1 failed, 7 succeeded
```

Gagal itu **benar**, karena kodenya memang belum diganti. Di Windows, perintah ini membutuhkan GCC.

**7f. Baru ganti kodenya.** Di `include/lampu.h`, ganti `jam < 5` menjadi `jam < 6`, lalu jalankan lagi:

```
8 test cases: 8 succeeded
```

**7g. Naikkan versinya.** Di `platformio.ini`, bagian `[env:lampu]`, ganti `v1.2` menjadi `v1.3`. Upload, lalu simpan di Git:

```bash
pio run -e lampu -t upload
git commit -am "Lampu menyala sampai jam 6 pagi"
git tag -a v1.3 -m "Menyala sampai jam 6 pagi"
```

**7h. Lihat datanya lagi.** Di data contoh, ganti `v1.2` di rumus tadi menjadi `v1.3`. Hasilnya `1`. Dari 11 hari turun jadi 1 hari, berarti perbaikannya kena. Kalau angkanya tidak turun, berarti tebakan kita salah, dan itu juga berguna karena ketahuan.

Selesai. Buat, uji, kirim, dengarkan, lalu berputar lagi.

## Tantangan: jadikan punya kalian

1. **Mudah: laporkan suhu chip.** Di `src/main.cpp`, tepat di bawah baris `catat(t, "hidup", ...)`, tambahkan:

   ```cpp
   catat(t, "suhu", temperatureRead());
   ```

   Upload, lalu lihat baris baru `suhu` di Google Sheets. Itu suhu **chip**, bukan suhu udara, dan di ESP32 biasa angkanya kurang teliti.
2. **Sedang: buat pertanyaan sendiri.** Satu pertanyaan tentang alat kalian, satu kejadian yang dicatat. Contohnya: "Pompanya menyala berapa kali sehari?"
3. **Sulit: catatan yang tahan mati listrik.** Sekarang antreannya di RAM, jadi hilang kalau listrik mati. Simpan di memori flash, tapi jangan terlalu sering menulis, karena flash bisa aus.

Datanya bercerita sesuatu yang tidak kalian duga? Tulis di [Issues](https://github.com/hendrieepis/data-lapangan-esp32/issues).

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

## Catatan

- Antrean ada di RAM dan muat 50 kejadian. Listrik mati sebelum terkirim, catatannya hilang.
- Satu kejadian bisa tercatat dua kali kalau jawaban Google tidak sampai ke alat.
- `setInsecure()` berarti sertifikat server tidak diperiksa. Cukup untuk belajar, jangan untuk data penting.
- Alamat dan kunci ikut masuk ke dalam firmware. Kalau firmware-nya dirilis publik, simpan keduanya di memori alat.
- Beri tahu orang di sekitar alat bahwa tombolnya dicatat, dan jangan mencatat nama.

**Yang sudah diuji:** program langkah 1, 2, 3, dan 5 sudah dicoba di M5StickS3, sampai data masuk ke Google Sheets, termasuk saat server mati lalu hidup lagi. Versi ESP32 biasa baru diuji sampai kompilasi. Sensor cahaya asli belum dicoba.

Ini kode untuk video episode 13 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
