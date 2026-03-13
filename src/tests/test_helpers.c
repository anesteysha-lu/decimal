#include "test.h"

s21_decimal s21_test_make_decimal(uint32_t low, uint32_t mid, uint32_t high,
                                  int scale, int sign) {
  s21_decimal result = {{(int)low, (int)mid, (int)high, 0}};
  uint32_t meta = ((uint32_t)(scale & 0xFF) << 16);

  if (sign) {
    meta |= 0x80000000u;
  }

  result.bits[3] = (int)meta;
  return result;
}

void s21_test_assert_decimal_eq(s21_decimal actual, s21_decimal expected) {
  for (int index = 0; index < 4; index++) {
    ck_assert_int_eq(actual.bits[index], expected.bits[index]);
  }
}
