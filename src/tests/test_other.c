#include "test.h"

static uint32_t s21_test_pow10_u32(int scale) {
  uint32_t result = 1;
  for (int i = 0; i < scale; i++) {
    result *= 10u;
  }
  return result;
}

static s21_decimal s21_test_make_small_decimal(uint32_t mantissa, int scale,
                                               int sign) {
  return s21_test_make_decimal(mantissa, 0, 0, scale, sign);
}

START_TEST(floor_rounds_positive_fraction_down) {
  s21_decimal value = s21_test_make_decimal(37, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_floor(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(floor_rounds_negative_fraction_to_more_negative_integer) {
  s21_decimal value = s21_test_make_decimal(59, 0, 0, 1, 1);
  s21_decimal expected = s21_test_make_decimal(6, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_floor(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(floor_keeps_integer_value) {
  s21_decimal value = s21_test_make_decimal(42, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_floor(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, value);
}
END_TEST

START_TEST(floor_discards_trailing_fractional_zeroes) {
  s21_decimal value = s21_test_make_decimal(4200, 0, 0, 2, 0);
  s21_decimal expected = s21_test_make_decimal(42, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_floor(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(floor_handles_small_negative_fraction) {
  s21_decimal value = s21_test_make_decimal(1, 0, 0, 4, 1);
  s21_decimal expected = s21_test_make_decimal(1, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_floor(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(floor_rejects_invalid_decimal) {
  s21_decimal value = {{1, 0, 0, 29 << 16}};

  int status = s21_floor(value, &(s21_decimal){{0}});

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(floor_rejects_null_result) {
  s21_decimal value = s21_test_make_decimal(37, 0, 0, 1, 0);

  int status = s21_floor(value, NULL);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(floor_handles_512_generated_fractional_values) {
  for (int idx = 0; idx < 512; idx++) {
    int sign = idx & 1;
    uint32_t integer_part = (uint32_t)((idx / 2) % 64);
    int scale = (idx % 3) + 1;
    uint32_t base = s21_test_pow10_u32(scale);
    uint32_t fractional_part = (uint32_t)(((idx * 17) % (base - 1)) + 1);
    uint32_t mantissa = integer_part * base + fractional_part;
    uint32_t expected_mantissa = integer_part + (sign ? 1u : 0u);
    int expected_sign = (sign && expected_mantissa != 0) ? 1 : 0;
    s21_decimal value = s21_test_make_small_decimal(mantissa, scale, sign);
    s21_decimal expected =
        s21_test_make_small_decimal(expected_mantissa, 0, expected_sign);
    s21_decimal result = {{0}};

    int status = s21_floor(value, &result);

    ck_assert_int_eq(status, 0);
    s21_test_assert_decimal_eq(result, expected);
  }
}
END_TEST

START_TEST(round_leaves_values_below_half) {
  s21_decimal value = s21_test_make_decimal(49, 0, 0, 2, 0);
  s21_decimal expected = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_rounds_values_above_half) {
  s21_decimal value = s21_test_make_decimal(149, 0, 0, 2, 0);
  s21_decimal expected = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_uses_bankers_rounding_for_even_result) {
  s21_decimal value = s21_test_make_decimal(25, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(2, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_uses_bankers_rounding_for_odd_result) {
  s21_decimal value = s21_test_make_decimal(35, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(4, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_handles_negative_midpoint) {
  s21_decimal value = s21_test_make_decimal(25, 0, 0, 1, 1);
  s21_decimal expected = s21_test_make_decimal(2, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_handles_negative_non_midpoint) {
  s21_decimal value = s21_test_make_decimal(26, 0, 0, 1, 1);
  s21_decimal expected = s21_test_make_decimal(3, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_propagates_carry_into_integer_part) {
  s21_decimal value = s21_test_make_decimal(9999995, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(1000000, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_discards_trailing_fractional_zeroes_before_rounding) {
  s21_decimal value = s21_test_make_decimal(2500, 0, 0, 3, 0);
  s21_decimal expected = s21_test_make_decimal(2, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(round_rejects_invalid_decimal) {
  s21_decimal value = {{1, 0, 0, 29 << 16}};
  s21_decimal result = {{0}};

  int status = s21_round(value, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(round_rejects_null_result) {
  s21_decimal value = s21_test_make_decimal(15, 0, 0, 1, 0);

  int status = s21_round(value, NULL);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(round_handles_512_generated_fractional_values) {
  for (int idx = 0; idx < 512; idx++) {
    int sign = idx & 1;
    uint32_t integer_part = (uint32_t)((idx / 2) % 64);
    int scale = (idx % 3) + 1;
    uint32_t base = s21_test_pow10_u32(scale);
    uint32_t fractional_part = (uint32_t)((idx * 19) % base);
    if ((idx % 8) == 0) {
      fractional_part = base / 2;
    }
    uint32_t mantissa = integer_part * base + fractional_part;
    uint32_t expected_mantissa = integer_part;
    uint64_t doubled_fraction = (uint64_t)fractional_part * 2u;

    if (doubled_fraction > base ||
        (doubled_fraction == base && ((integer_part & 1u) != 0))) {
      expected_mantissa++;
    }

    s21_decimal value = s21_test_make_small_decimal(mantissa, scale, sign);
    s21_decimal expected = s21_test_make_small_decimal(
        expected_mantissa, 0, (sign && expected_mantissa != 0) ? 1 : 0);
    s21_decimal result = {{0}};

    int status = s21_round(value, &result);

    ck_assert_int_eq(status, 0);
    s21_test_assert_decimal_eq(result, expected);
  }
}
END_TEST

START_TEST(truncate_drops_positive_fraction) {
  s21_decimal value = s21_test_make_decimal(123456, 0, 0, 3, 0);
  s21_decimal expected = s21_test_make_decimal(123, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(truncate_drops_negative_fraction_toward_zero) {
  s21_decimal value = s21_test_make_decimal(9, 0, 0, 1, 1);
  s21_decimal expected = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(truncate_keeps_integer_value) {
  s21_decimal value = s21_test_make_decimal(42, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, value);
}
END_TEST

START_TEST(truncate_removes_fraction_even_if_it_has_trailing_zeroes) {
  s21_decimal value = s21_test_make_decimal(123400, 0, 0, 4, 0);
  s21_decimal expected = s21_test_make_decimal(12, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(truncate_rejects_invalid_decimal) {
  s21_decimal value = {{1, 0, 0, 29 << 16}};
  s21_decimal result = {{0}};

  int status = s21_truncate(value, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(truncate_rejects_null_result) {
  s21_decimal value = s21_test_make_decimal(123, 0, 0, 1, 0);

  int status = s21_truncate(value, NULL);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(truncate_handles_512_generated_fractional_values) {
  for (int idx = 0; idx < 512; idx++) {
    int sign = idx & 1;
    uint32_t integer_part = (uint32_t)((idx / 2) % 64);
    int scale = (idx % 4) + 1;
    uint32_t base = s21_test_pow10_u32(scale);
    uint32_t fractional_part = (uint32_t)((idx * 23) % base);
    uint32_t mantissa = integer_part * base + fractional_part;
    s21_decimal value = s21_test_make_small_decimal(mantissa, scale, sign);
    s21_decimal expected = s21_test_make_small_decimal(
        integer_part, 0, (sign && integer_part != 0) ? 1 : 0);
    s21_decimal result = {{0}};

    int status = s21_truncate(value, &result);

    ck_assert_int_eq(status, 0);
    s21_test_assert_decimal_eq(result, expected);
  }
}
END_TEST

START_TEST(negate_flips_sign_bit) {
  s21_decimal value = s21_test_make_decimal(42, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(42, 0, 0, 0, 1);
  s21_decimal result = {{0}};

  int status = s21_negate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(negate_turns_negative_zero_into_positive_zero) {
  s21_decimal value = s21_test_make_decimal(0, 0, 0, 0, 1);
  s21_decimal expected = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_negate(value, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(negate_rejects_null_result) {
  s21_decimal value = s21_test_make_decimal(42, 0, 0, 0, 0);

  int status = s21_negate(value, NULL);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(negate_handles_512_generated_values) {
  for (int idx = 0; idx < 512; idx++) {
    uint32_t mantissa = (uint32_t)((idx * 97) % 100000u);
    int scale = idx % 6;
    int sign = idx & 1;
    s21_decimal value = s21_test_make_small_decimal(mantissa, scale, sign);
    s21_decimal expected =
        s21_test_make_small_decimal(mantissa, scale, sign ^ 1);
    s21_decimal result = {{0}};

    int status = s21_negate(value, &result);

    ck_assert_int_eq(status, 0);
    s21_test_assert_decimal_eq(result, expected);
  }
}
END_TEST

Suite *s21_other_suite(void) {
  Suite *suite = suite_create("s21_other");
  TCase *test_case = tcase_create("core");

  tcase_add_test(test_case, floor_rounds_positive_fraction_down);
  tcase_add_test(test_case,
                 floor_rounds_negative_fraction_to_more_negative_integer);
  tcase_add_test(test_case, floor_keeps_integer_value);
  tcase_add_test(test_case, floor_discards_trailing_fractional_zeroes);
  tcase_add_test(test_case, floor_handles_small_negative_fraction);
  tcase_add_test(test_case, floor_rejects_invalid_decimal);
  tcase_add_test(test_case, floor_rejects_null_result);
  tcase_add_test(test_case, floor_handles_512_generated_fractional_values);

  tcase_add_test(test_case, round_leaves_values_below_half);
  tcase_add_test(test_case, round_rounds_values_above_half);
  tcase_add_test(test_case, round_uses_bankers_rounding_for_even_result);
  tcase_add_test(test_case, round_uses_bankers_rounding_for_odd_result);
  tcase_add_test(test_case, round_handles_negative_midpoint);
  tcase_add_test(test_case, round_handles_negative_non_midpoint);
  tcase_add_test(test_case, round_propagates_carry_into_integer_part);
  tcase_add_test(test_case,
                 round_discards_trailing_fractional_zeroes_before_rounding);
  tcase_add_test(test_case, round_rejects_invalid_decimal);
  tcase_add_test(test_case, round_rejects_null_result);
  tcase_add_test(test_case, round_handles_512_generated_fractional_values);

  tcase_add_test(test_case, truncate_drops_positive_fraction);
  tcase_add_test(test_case, truncate_drops_negative_fraction_toward_zero);
  tcase_add_test(test_case, truncate_keeps_integer_value);
  tcase_add_test(test_case,
                 truncate_removes_fraction_even_if_it_has_trailing_zeroes);
  tcase_add_test(test_case, truncate_rejects_invalid_decimal);
  tcase_add_test(test_case, truncate_rejects_null_result);
  tcase_add_test(test_case, truncate_handles_512_generated_fractional_values);

  tcase_add_test(test_case, negate_flips_sign_bit);
  tcase_add_test(test_case, negate_turns_negative_zero_into_positive_zero);
  tcase_add_test(test_case, negate_rejects_null_result);
  tcase_add_test(test_case, negate_handles_512_generated_values);

  suite_add_tcase(suite, test_case);
  return suite;
}
