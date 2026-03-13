#include <stdio.h>
#include <stdlib.h>

#include "../../s21_decimal.h"
#include "../test.h"

static unsigned long long test_div_mix64(unsigned long long value) {
  value += 0x9E3779B97F4A7C15ULL;
  value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ULL;
  value = (value ^ (value >> 27)) * 0x94D049BB133111EBULL;
  return value ^ (value >> 31);
}

static uint64_t test_div_pow10(int power) {
  uint64_t result = 1;
  for (int i = 0; i < power; i++) {
    result *= 10;
  }
  return result;
}

static uint64_t test_div_pow_uint(int base, int power) {
  uint64_t result = 1;
  for (int i = 0; i < power; i++) {
    result *= (unsigned)base;
  }
  return result;
}

static s21_decimal test_div_make_decimal_u64(uint64_t mantissa, int scale,
                                             int sign) {
  s21_decimal result = {{0}};

  result.bits[0] = (int)(uint32_t)mantissa;
  result.bits[1] = (int)(uint32_t)(mantissa >> 32);
  result.bits[2] = 0;
  result.bits[3] = (int)((uint32_t)(scale & 0xFF) << 16);
  if (sign) {
    result.bits[3] |= (int)0x80000000u;
  }

  return result;
}

static void test_div_ok_bits(s21_decimal decimal1, s21_decimal decimal2,
                             s21_decimal check) {
  s21_decimal result = {{0}};
  int code = s21_div(decimal1, decimal2, &result);

  ck_assert_int_eq(code, TEST_ARITHMETIC_OK);
  for (int i = 0; i < 4; i++) {
    ck_assert_int_eq(result.bits[i], check.bits[i]);
  }
}

static void test_div_fail_code(s21_decimal decimal1, s21_decimal decimal2,
                               int code_check) {
  s21_decimal result = {{0}};
  int code = s21_div(decimal1, decimal2, &result);

  ck_assert_int_eq(code, code_check);
}

START_TEST(test_div_null_result) {
  s21_decimal decimal1 = {{1, 0, 0, 0}};
  s21_decimal decimal2 = {{1, 0, 0, 0}};
  int code = s21_div(decimal1, decimal2, NULL);

  ck_assert_int_ne(code, TEST_ARITHMETIC_OK);
}
END_TEST

START_TEST(test_div_zero_divisor) {
  s21_decimal decimal1 = {{1, 0, 0, 0}};
  s21_decimal decimal2 = {{0, 0, 0, 0}};

  test_div_fail_code(decimal1, decimal2, TEST_ARITHMETIC_ZERO_DIV);
}
END_TEST

START_TEST(test_div_zero_by_max_returns_zero) {
  s21_decimal decimal1 = {{0, 0, 0, 0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{0, 0, 0, 0}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_max_by_one_returns_max) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal decimal2 = {{1, 0, 0, 0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_max_by_max_returns_one) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{1, 0, 0, 0}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_max_by_ten_is_exact) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal decimal2 = {{10, 0, 0, 0}};
  s21_decimal check = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_one_by_pow10_28_returns_min_scale) {
  s21_decimal decimal1 = {{1, 0, 0, 0}};
  s21_decimal decimal2 = {{0x10000000, 0x3E250261, 0x204FCE5E, 0}};
  s21_decimal check = {{1, 0, 0, 0x001C0000}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_one_by_three_repeating_fraction) {
  s21_decimal decimal1 = {{1, 0, 0, 0}};
  s21_decimal decimal2 = {{3, 0, 0, 0}};
  s21_decimal check = {{0x05555555, 0x14B700CB, 0x0AC544CA, 0x001C0000}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_two_by_three_rounds_last_digit_up) {
  s21_decimal decimal1 = {{2, 0, 0, 0}};
  s21_decimal decimal2 = {{3, 0, 0, 0}};
  s21_decimal check = {{0x0AAAAAAB, 0x296E0196, 0x158A8994, 0x001C0000}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_large_negative_sign_is_preserved) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal check = {{1, 0, 0, 0x80000000}};

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_positive_overflow_on_divide_by_tenth) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal decimal2 = {{1, 0, 0, 0x00010000}};

  test_div_fail_code(decimal1, decimal2, TEST_ARITHMETIC_BIG);
}
END_TEST

START_TEST(test_div_negative_overflow_on_divide_by_tenth) {
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal decimal2 = {{1, 0, 0, 0x00010000}};

  test_div_fail_code(decimal1, decimal2, TEST_ARITHMETIC_SMALL);
}
END_TEST

START_TEST(test_div_generated_large_exact_integer_cases) {
  unsigned long long mixed_q = test_div_mix64((unsigned long long)_i + 1ULL);
  unsigned long long mixed_b =
      test_div_mix64((unsigned long long)_i + 0xABCDEFULL);
  uint64_t quotient = (mixed_q % 1000000000ULL) + 1;
  uint64_t divisor = (mixed_b % 1000000000ULL) + 1;
  uint64_t dividend = quotient * divisor;
  int sign1 = _i & 1;
  int sign2 = (_i >> 1) & 1;

  s21_decimal decimal1 = test_div_make_decimal_u64(dividend, 0, sign1);
  s21_decimal decimal2 = test_div_make_decimal_u64(divisor, 0, sign2);
  s21_decimal check = test_div_make_decimal_u64(quotient, 0, sign1 ^ sign2);

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_generated_scaled_exact_integer_cases) {
  int scale2 = _i % 6;
  int delta = (_i / 6) % 9 + 1;
  int scale1 = scale2 + delta;
  unsigned long long mixed_q =
      test_div_mix64((unsigned long long)_i + 0x123456ULL);
  unsigned long long mixed_b =
      test_div_mix64((unsigned long long)_i + 0x654321ULL);
  uint64_t quotient = (mixed_q % 100000ULL) + 1;
  uint64_t divisor = (mixed_b % 10000ULL) + 1;
  uint64_t dividend = quotient * divisor * test_div_pow10(scale1 - scale2);
  int sign1 = _i & 1;
  int sign2 = (_i >> 1) & 1;

  s21_decimal decimal1 = test_div_make_decimal_u64(dividend, scale1, sign1);
  s21_decimal decimal2 = test_div_make_decimal_u64(divisor, scale2, sign2);
  s21_decimal check = test_div_make_decimal_u64(quotient, 0, sign1 ^ sign2);

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

START_TEST(test_div_generated_terminating_fraction_cases) {
  int pow2 = _i % 7;
  int pow5 = (_i / 7) % 7;
  int scale = (pow2 > pow5) ? pow2 : pow5;
  unsigned long long mixed_q =
      test_div_mix64((unsigned long long)_i + 0xCAFEBABEULL);
  uint64_t numerator = (mixed_q % 1000000000000ULL) + 1;
  uint64_t divisor = test_div_pow_uint(2, pow2) * test_div_pow_uint(5, pow5);
  uint64_t expected = numerator * test_div_pow10(scale) / divisor;
  int sign1 = _i & 1;
  int sign2 = (_i >> 1) & 1;

  while (scale > 0 && expected % 10 == 0) {
    expected /= 10;
    scale--;
  }

  s21_decimal decimal1 = test_div_make_decimal_u64(numerator, 0, sign1);
  s21_decimal decimal2 = test_div_make_decimal_u64(divisor, 0, sign2);
  s21_decimal check = test_div_make_decimal_u64(expected, scale, sign1 ^ sign2);

  test_div_ok_bits(decimal1, decimal2, check);
}
END_TEST

Suite *suite_div(void) {
  Suite *suite = suite_create("\033[33ms21_div\033[0m");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_div_null_result);
  tcase_add_test(tc_core, test_div_zero_divisor);
  tcase_add_test(tc_core, test_div_zero_by_max_returns_zero);
  tcase_add_test(tc_core, test_div_max_by_one_returns_max);
  tcase_add_test(tc_core, test_div_max_by_max_returns_one);
  tcase_add_test(tc_core, test_div_max_by_ten_is_exact);
  tcase_add_test(tc_core, test_div_one_by_pow10_28_returns_min_scale);
  tcase_add_test(tc_core, test_div_one_by_three_repeating_fraction);
  tcase_add_test(tc_core, test_div_two_by_three_rounds_last_digit_up);
  tcase_add_test(tc_core, test_div_large_negative_sign_is_preserved);
  tcase_add_test(tc_core, test_div_positive_overflow_on_divide_by_tenth);
  tcase_add_test(tc_core, test_div_negative_overflow_on_divide_by_tenth);
  tcase_add_loop_test(tc_core, test_div_generated_large_exact_integer_cases, 0,
                      384);
  tcase_add_loop_test(tc_core, test_div_generated_scaled_exact_integer_cases, 0,
                      320);
  tcase_add_loop_test(tc_core, test_div_generated_terminating_fraction_cases, 0,
                      320);
  suite_add_tcase(suite, tc_core);

  return suite;
}
