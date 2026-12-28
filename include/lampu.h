// Isinya cuma keputusan. Tidak ada pin, jadi bisa diuji di laptop.
#pragma once

// Permintaan awal: lampu menyala dari jam 6 sore sampai jam 5 pagi.
inline bool harusMenyala(int jam) {
  return jam >= 18 || jam < 5;
}
