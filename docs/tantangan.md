# Tantangan: jadikan punya kalian

1. **Mudah: laporkan suhu chip.** Di `src/main.cpp`, tepat di bawah baris `catat(t, "hidup", ...)`, tambahkan:

        catat(t, "suhu", temperatureRead());

    Upload, lalu lihat baris baru `suhu` di Google Sheets. Itu suhu **chip**, bukan suhu udara, dan di ESP32 biasa angkanya kurang teliti.

2. **Sedang: buat pertanyaan sendiri.** Satu pertanyaan tentang alat kalian, satu kejadian yang dicatat. Contohnya: "Pompanya menyala berapa kali sehari?"
3. **Sulit: catatan yang tahan mati listrik.** Sekarang antreannya di RAM, jadi hilang kalau listrik mati. Simpan di memori flash, tapi jangan terlalu sering menulis, karena flash bisa aus.

Datanya bercerita sesuatu yang tidak kalian duga? Tulis di [Issues](https://github.com/hendrieepis/data-lapangan-esp32/issues).
