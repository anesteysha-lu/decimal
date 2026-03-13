#include "test.h"

static uint32_t s21_test_convert_mix32(uint32_t value) {
  value ^= value >> 16;
  value *= 0x7feb352dU;
  value ^= value >> 15;
  value *= 0x846ca68bU;
  value ^= value >> 16;
  return value;
}

static uint32_t s21_test_convert_pow10(int power) {
  uint32_t result = 1;
  for (int i = 0; i < power; i++) {
    result *= 10u;
  }
  return result;
}

static s21_decimal s21_test_convert_normalized(uint32_t mantissa, int scale,
                                               int sign) {
  while (scale > 0 && mantissa % 10u == 0) {
    mantissa /= 10u;
    scale--;
  }
  return s21_test_make_decimal(mantissa, 0, 0, scale, sign);
}

START_TEST(from_int_to_decimal_keeps_sign_and_value) {
  s21_decimal expected = s21_test_make_decimal(123, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_from_int_to_decimal(-123, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_int_to_decimal_generated_cases) {
  uint32_t mixed = s21_test_convert_mix32((uint32_t)_i + 1u);
  int src = (int)(mixed & 0x7FFFFFFFu);
  if ((_i & 1) != 0) {
    src = -src;
  }
  s21_decimal expected = s21_test_make_decimal(
      (uint32_t)(src < 0 ? -(int64_t)src : src), 0, 0, 0, src < 0);
  s21_decimal result = {{0}};

  int status = s21_from_int_to_decimal(src, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_decimal_to_int_truncates_fraction) {
  s21_decimal value = s21_test_make_decimal(1239, 0, 0, 1, 0);
  int result = 0;

  int status = s21_from_decimal_to_int(value, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, 123);
}
END_TEST

START_TEST(from_decimal_to_int_generated_cases) {
  uint32_t mixed = s21_test_convert_mix32((uint32_t)_i + 0x13579BDFu);
  int scale = _i % 7;
  uint32_t whole = mixed % 1000u;
  uint32_t frac = scale ? (mixed / 17u) % s21_test_convert_pow10(scale) : 0u;
  uint32_t mantissa = whole * s21_test_convert_pow10(scale) + frac;
  int sign = (_i >> 3) & 1;
  s21_decimal value = s21_test_make_decimal(mantissa, 0, 0, scale, sign);
  int result = 0;
  int expected = sign ? -(int)whole : (int)whole;

  int status = s21_from_decimal_to_int(value, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_converts_simple_value) {
  s21_decimal expected = s21_test_make_decimal(15, 0, 0, 1, 0);
  s21_decimal result = {{0}};

  int status = s21_from_float_to_decimal(1.5f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_zero_returns_zero) {
  s21_decimal result = {{123, 456, 789, 0x80010000}};

  int status = s21_from_float_to_decimal(0.0f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, s21_test_make_decimal(0, 0, 0, 0, 0));
}
END_TEST

START_TEST(from_float_to_decimal_generated_cases) {
  uint32_t mixed = s21_test_convert_mix32((uint32_t)_i + 0x2468ACE1u);
  int scale = _i % 6;
  uint32_t mantissa = (mixed % 900000u) + 1u;
  int sign = (_i >> 2) & 1;
  float src = (float)mantissa / (float)s21_test_convert_pow10(scale);
  s21_decimal expected = s21_test_convert_normalized(mantissa, scale, sign);
  s21_decimal result = {{0}};

  if (sign) {
    src = -src;
  }

  int status = s21_from_float_to_decimal(src, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_rejects_too_small_value) {
  s21_decimal result = {{123, 0, 0, 0}};

  int status = s21_from_float_to_decimal(1e-29f, &result);

  ck_assert_int_eq(status, 1);
  s21_test_assert_decimal_eq(result, s21_test_make_decimal(0, 0, 0, 0, 0));
}
END_TEST

START_TEST(from_float_to_decimal_rounds_up_to_integer) {
  s21_decimal expected = s21_test_make_decimal(10, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_from_float_to_decimal(9.9999999f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_rounds_to_7_significant_digits) {
  s21_decimal expected = s21_test_make_decimal(1234568, 0, 0, 6, 0);
  s21_decimal result = {{0}};

  int status = s21_from_float_to_decimal(1.2345678f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_trims_scale_after_rounding) {
  s21_decimal expected = s21_test_make_decimal(1, 0, 0, 23, 0);
  s21_decimal result = {{0}};

  int status = s21_from_float_to_decimal(1.000005e-23f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_float_to_decimal_rounds_when_scale_exceeds_28) {
  s21_decimal expected = s21_test_make_decimal(100001, 0, 0, 28, 0);
  s21_decimal result = {{0}};

  int status = s21_from_float_to_decimal(1.000009e-23f, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(from_decimal_to_float_converts_simple_value) {
  s21_decimal value = s21_test_make_decimal(125, 0, 0, 1, 0);
  float result = 0.0f;

  int status = s21_from_decimal_to_float(value, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_double_eq_tol(result, 12.5, 1e-6);
}
END_TEST

START_TEST(from_decimal_to_float_generated_cases) {
  uint32_t mixed = s21_test_convert_mix32((uint32_t)_i + 0x10293847u);
  int scale = _i % 7;
  uint32_t mantissa = (mixed % 5000000u) + 1u;
  int sign = (_i >> 1) & 1;
  s21_decimal value = s21_test_make_decimal(mantissa, 0, 0, scale, sign);
  long double expected = (long double)mantissa;
  float result = 0.0f;

  for (int i = 0; i < scale; i++) {
    expected /= 10.0L;
  }
  if (sign) {
    expected = -expected;
  }

  int status = s21_from_decimal_to_float(value, &result);
  float tolerance = fabsf((float)expected) * 1e-6f + 1e-6f;

  ck_assert_int_eq(status, 0);
  ck_assert_float_eq_tol(result, (float)expected, tolerance);
}
END_TEST

START_TEST(from_decimal_to_int_handles_int_min) {
  s21_decimal value = {{0x80000000u, 0, 0, 0x80000000u}};
  int result = 0;

  int status = s21_from_decimal_to_int(value, &result);

  ck_assert_int_eq(status, 0);
  ck_assert_int_eq(result, (int)0x80000000u);
}
END_TEST

START_TEST(from_decimal_to_float_rejects_invalid_decimal) {
  s21_decimal value = {{0, 0, 0, 0x7FFFFFFF}};
  float result = 42.0f;

  int status = s21_from_decimal_to_float(value, &result);

  ck_assert_int_eq(status, 1);
  ck_assert_double_eq_tol(result, 0.0, 1e-7);
}
END_TEST

Suite *s21_convertors_suite(void) {
  Suite *suite = suite_create("s21_convertors");
  TCase *test_case = tcase_create("core");

  tcase_add_test(test_case, from_int_to_decimal_keeps_sign_and_value);
  tcase_add_loop_test(test_case, from_int_to_decimal_generated_cases, 0, 512);
  tcase_add_test(test_case, from_decimal_to_int_truncates_fraction);
  tcase_add_loop_test(test_case, from_decimal_to_int_generated_cases, 0, 512);
  tcase_add_test(test_case, from_float_to_decimal_converts_simple_value);
  tcase_add_test(test_case, from_float_to_decimal_zero_returns_zero);
  tcase_add_loop_test(test_case, from_float_to_decimal_generated_cases, 0, 512);
  tcase_add_test(test_case, from_float_to_decimal_rejects_too_small_value);
  tcase_add_test(test_case, from_float_to_decimal_rounds_up_to_integer);
  tcase_add_test(test_case,
                 from_float_to_decimal_rounds_to_7_significant_digits);
  tcase_add_test(test_case, from_float_to_decimal_trims_scale_after_rounding);
  tcase_add_test(test_case, from_float_to_decimal_rounds_when_scale_exceeds_28);
  tcase_add_test(test_case, from_decimal_to_float_converts_simple_value);
  tcase_add_loop_test(test_case, from_decimal_to_float_generated_cases, 0, 512);
  tcase_add_test(test_case, from_decimal_to_int_handles_int_min);
  tcase_add_test(test_case, from_decimal_to_float_rejects_invalid_decimal);
  suite_add_tcase(suite, test_case);

  return suite;
}
