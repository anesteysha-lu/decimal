#include "test.h"

START_TEST(equal_ignores_trailing_zeros) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(10, 0, 0, 1, 0);

  ck_assert_int_eq(s21_is_equal(left, right), 1);
  ck_assert_int_eq(s21_is_not_equal(left, right), 0);
}
END_TEST

START_TEST(less_handles_negative_values) {
  s21_decimal left = s21_test_make_decimal(1, 0, 0, 0, 1);
  s21_decimal right = s21_test_make_decimal(0, 0, 0, 0, 0);

  ck_assert_int_eq(s21_is_less(left, right), 1);
  ck_assert_int_eq(s21_is_greater(left, right), 0);
}
END_TEST

START_TEST(greater_or_equal_on_identical_values) {
  s21_decimal left = s21_test_make_decimal(42, 0, 0, 0, 0);
  s21_decimal right = s21_test_make_decimal(42, 0, 0, 0, 0);

  ck_assert_int_eq(s21_is_greater_or_equal(left, right), 1);
  ck_assert_int_eq(s21_is_less_or_equal(left, right), 1);
}
END_TEST

START_TEST(opposite_signed_zeros_are_equal) {
  s21_decimal plus_zero = s21_test_make_decimal(0, 0, 0, 0, 0);
  s21_decimal minus_zero = s21_test_make_decimal(0, 0, 0, 0, 1);

  ck_assert_int_eq(s21_is_equal(plus_zero, minus_zero), 1);
  ck_assert_int_eq(s21_is_greater(plus_zero, minus_zero), 0);
  ck_assert_int_eq(s21_is_less(plus_zero, minus_zero), 0);
}
END_TEST

Suite *s21_comparison_suite(void) {
  Suite *suite = suite_create("s21_comparison");
  TCase *test_case = tcase_create("core");

  tcase_add_test(test_case, equal_ignores_trailing_zeros);
  tcase_add_test(test_case, less_handles_negative_values);
  tcase_add_test(test_case, greater_or_equal_on_identical_values);
  tcase_add_test(test_case, opposite_signed_zeros_are_equal);
  suite_add_tcase(suite, test_case);

  return suite;
}
