#include <unity.h>
#include "lampu.h"
#include "catatan.h"

void setUp() { jumlah = 0; }
void tearDown() {}

void jam_19_menyala() { TEST_ASSERT_TRUE(harusMenyala(19)); }
void jam_2_menyala()  { TEST_ASSERT_TRUE(harusMenyala(2)); }
void jam_12_mati()    { TEST_ASSERT_FALSE(harusMenyala(12)); }
void jam_18_menyala() { TEST_ASSERT_TRUE(harusMenyala(18)); }
void jam_5_mati()     { TEST_ASSERT_FALSE(harusMenyala(5)); }

void catatan_urut_dari_yang_lama() {
  catat(100, "tombol", 1);
  catat(200, "tombol", 0);
  buangTerlama();
  TEST_ASSERT_EQUAL(1, jumlah);
  TEST_ASSERT_EQUAL(200, antre[0].waktu);
}

void penuh_yang_lama_mengalah() {
  for (int i = 0; i < MUAT + 3; i++) catat(i, "tombol", 1);
  TEST_ASSERT_EQUAL(MUAT, jumlah);
  TEST_ASSERT_EQUAL(3, antre[0].waktu);
  TEST_ASSERT_EQUAL(MUAT + 2, antre[MUAT - 1].waktu);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(jam_19_menyala);
  RUN_TEST(jam_2_menyala);
  RUN_TEST(jam_12_mati);
  RUN_TEST(jam_18_menyala);
  RUN_TEST(jam_5_mati);
  RUN_TEST(catatan_urut_dari_yang_lama);
  RUN_TEST(penuh_yang_lama_mengalah);
  UNITY_END();
}
