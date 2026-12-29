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

![Blok diagram cara kerjanya](gambar/alur.svg)

Mulainya dari **pertanyaan**, bukan dari data: jadwalnya sudah pas? Dari situ baru ketahuan yang perlu dicatat cuma waktu tombol ditekan.

[Mulai: Yang disiapkan](persiapan.md){ .tombol }
