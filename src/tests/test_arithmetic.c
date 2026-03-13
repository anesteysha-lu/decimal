#include "test.h"

START_TEST(add_zero_zero_returns_zero) {
  s21_decimal zero = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_add(zero, zero, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, zero);
}
END_TEST

START_TEST(add_simple_positive_numbers) {
  s21_decimal left = s21_test_make_decimal(12, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(15, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_add(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(add_decimal_with_same_scale) {
  s21_decimal left = s21_test_make_decimal(125, 0, 0, 1, 0);
  s21_decimal right = s21_test_make_decimal(375, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(50, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_add(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(add_positive_and_negative_numbers) {
  s21_decimal left = s21_test_make_decimal(100, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(25, 0, 0, 0, 1);
  s21_decimal expected = s21_test_make_decimal(75, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_add(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(add_rejects_null_result) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(1, 0, 0, 0, 0);

  int status = s21_add(left, right, NULL);

  ck_assert_int_eq(status, 1);
}
END_TEST

START_TEST(mul_combines_scales_and_value) {
  s21_decimal left = s21_test_make_decimal(25, 0, 0, 1, 0);
  s21_decimal right = s21_test_make_decimal(4, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(100, 0, 0, 2, 0);
  s21_decimal result = {{0}};

  int status = s21_mul(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(mul_uses_product_not_left_operand) {
  s21_decimal left = s21_test_make_decimal(12, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(36, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_mul(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(mul_rounds_scale_over_28_to_even) {
  s21_decimal left = {{0x816D8019, 0x18DE76, 0x0, 0x800F0000}};
  s21_decimal right = {{0x5, 0x0, 0x0, 0x800E0000}};
  s21_decimal expected = {{0x40B6C00C, 0xC6F3B, 0x0, 0x1C0000}};
  s21_decimal result = {{0}};

  int status = s21_mul(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(mul_too_small_returns_small_error) {
  s21_decimal left = {{0x19, 0x0, 0x0, 0x80100000}};
  s21_decimal right = {{0x5, 0x0, 0x0, 0x80100000}};
  s21_decimal expected = {{0x0, 0x0, 0x0, 0x1C0000}};
  s21_decimal result = {{0}};

  int status = s21_mul(left, right, &result);

  ck_assert_int_eq(status, 2);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_simple_positive_numbers) {
  s21_decimal left = s21_test_make_decimal(12, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(4, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_exact_fraction) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(8, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(125, 0, 0, 3, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_with_scale_normalization) {
  s21_decimal left = s21_test_make_decimal(15, 0, 0, 1, 0);
  s21_decimal right = s21_test_make_decimal(5, 0, 0, 1, 0);
  s21_decimal expected = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_sign_is_applied) {
  s21_decimal left = s21_test_make_decimal(5, 0, 0, 0, 1);
  s21_decimal right = s21_test_make_decimal(2, 0, 0, 0, 0);
  s21_decimal expected = s21_test_make_decimal(25, 0, 0, 1, 1);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_by_zero_returns_error) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal zero = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, zero, &result);

  ck_assert_int_eq(status, 3);
}
END_TEST

START_TEST(div_max_by_one_returns_max) {
  s21_decimal left =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal right = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal expected =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_max_by_max_returns_one) {
  s21_decimal left =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal right =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal expected = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_max_by_ten_is_exact) {
  s21_decimal left =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal right = s21_test_make_decimal(10, 0, 0, 0, 0);
  s21_decimal expected =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_one_by_pow10_28_returns_min_scale) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal right =
      s21_test_make_decimal(0x10000000u, 0x3E250261u, 0x204FCE5Eu, 0, 0);
  s21_decimal expected = s21_test_make_decimal(1, 0, 0, 28, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_one_by_three_keeps_28_digits) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(3, 0, 0, 0, 0);
  s21_decimal expected =
      s21_test_make_decimal(0x05555555u, 0x14B700CBu, 0x0AC544CAu, 28, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 0);
  s21_test_assert_decimal_eq(result, expected);
}
END_TEST

START_TEST(div_max_by_tenth_overflows) {
  s21_decimal left =
      s21_test_make_decimal(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0, 0);
  s21_decimal right = s21_test_make_decimal(1, 0, 0, 1, 0);
  s21_decimal result = {{0}};

  int status = s21_div(left, right, &result);

  ck_assert_int_eq(status, 1);
}
END_TEST

Suite *s21_arithmetic_suite(void) {
  Suite *suite = suite_create("s21_arithmetic");
  TCase *test_case = tcase_create("core");

  tcase_add_test(test_case, add_zero_zero_returns_zero);
  tcase_add_test(test_case, add_simple_positive_numbers);
  tcase_add_test(test_case, add_decimal_with_same_scale);
  tcase_add_test(test_case, add_positive_and_negative_numbers);
  tcase_add_test(test_case, add_rejects_null_result);
  tcase_add_test(test_case, mul_combines_scales_and_value);
  tcase_add_test(test_case, mul_uses_product_not_left_operand);
  tcase_add_test(test_case, mul_rounds_scale_over_28_to_even);
  tcase_add_test(test_case, mul_too_small_returns_small_error);
  tcase_add_test(test_case, div_simple_positive_numbers);
  tcase_add_test(test_case, div_exact_fraction);
  tcase_add_test(test_case, div_with_scale_normalization);
  tcase_add_test(test_case, div_sign_is_applied);
  tcase_add_test(test_case, div_by_zero_returns_error);
  tcase_add_test(test_case, div_max_by_one_returns_max);
  tcase_add_test(test_case, div_max_by_max_returns_one);
  tcase_add_test(test_case, div_max_by_ten_is_exact);
  tcase_add_test(test_case, div_one_by_pow10_28_returns_min_scale);
  tcase_add_test(test_case, div_one_by_three_keeps_28_digits);
  tcase_add_test(test_case, div_max_by_tenth_overflows);
  suite_add_tcase(suite, test_case);

  return suite;
}
