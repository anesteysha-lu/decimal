#include "../test.h"

START_TEST(misc_test_decimal_valid_1) {
  s21_decimal value = s21_decimal_zero();
  int expected = 0;
  int result = s21_is_decimal_valid(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(misc_test_decimal_valid_2) {
  s21_decimal value = s21_decimal_one();
  int expected = 0;
  int result = s21_is_decimal_valid(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(misc_test_decimal_valid_3) {
  s21_decimal value = {{0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
  int expected = 1;
  int result = s21_is_decimal_valid(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(misc_test_decimal_valid_4) {
  s21_decimal value = {{0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000}};
  int expected = 1;
  int result = s21_is_decimal_valid(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(misc_test_decimal_zero_1) {
  s21_decimal value = {{0x123, 0x123, 0x2, 0x0}};
  int expected = 0;
  int result = s21_is_decimal_zero(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_swap_1) {
  s21_decimal value_1 = {{1, 0, 0, 0}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  s21_swap(&value_1, &value_2);
  ck_assert_int_eq(value_1.bits[0], 2);
  ck_assert_int_eq(value_2.bits[0], 1);
}
END_TEST

START_TEST(accessors_test_swap_2) {
  s21_decimal value_1 = {{3, 0, 0, 0}};
  s21_decimal value_2 = {{3, 0, 0, 0}};
  s21_swap(&value_1, &value_2);
  ck_assert_int_eq(value_1.bits[0], 3);
  ck_assert_int_eq(value_2.bits[0], 3);
}
END_TEST

START_TEST(accessors_test_swap_3) {
  s21_decimal value_1 = {{0, 0, 0, 0}};
  s21_decimal value_2 = {{3, 0, 0, 0}};
  s21_swap(&value_1, &value_2);
  ck_assert_int_eq(value_1.bits[0], 3);
  ck_assert_int_eq(value_2.bits[0], 0);
}
END_TEST

Suite *s21_misc_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_misc\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_misc_core");
  tcase_add_test(tc_core, misc_test_decimal_valid_1);
  tcase_add_test(tc_core, misc_test_decimal_valid_2);
  tcase_add_test(tc_core, misc_test_decimal_valid_3);
  tcase_add_test(tc_core, misc_test_decimal_valid_4);
  tcase_add_test(tc_core, misc_test_decimal_zero_1);
  tcase_add_test(tc_core, accessors_test_swap_1);
  tcase_add_test(tc_core, accessors_test_swap_2);
  tcase_add_test(tc_core, accessors_test_swap_3);
  suite_add_tcase(s, tc_core);
  return s;
}