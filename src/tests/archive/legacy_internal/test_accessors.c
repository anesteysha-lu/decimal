#include "../test.h"

START_TEST(accessors_test_get_exponent_1) {
  s21_decimal value = s21_decimal_zero();
  int expected = 0;
  int result = s21_get_exponent(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_exponent_2) {
  s21_decimal value = {{12, 0, 0, 0}};
  int expected = 0;
  int result = s21_get_exponent(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_exponent_1) {
  s21_decimal value = {{1, 0, 0, 0}};
  int exponent = 8;
  int expected = 8;
  s21_set_exponent(&value, exponent);
  int result = s21_get_exponent(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_exponent_2) {
  s21_decimal value = {{-1, -1, -1, 0}};
  int exponent = 0;
  int expected = 0;
  s21_set_exponent(&value, exponent);
  int result = s21_get_exponent(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_sign_1) {
  s21_decimal value = s21_decimal_zero();
  int expected = 0;
  int result = s21_get_sign(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_sign_2) {
  s21_decimal value = {{-1, -1, -1, 0}};
  int expected = 0;
  int result = s21_get_sign(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_sign_3) {
  s21_decimal value = {{1, 0, 0, 0}};
  int expected = 0;
  int result = s21_get_sign(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_sign_1) {
  s21_decimal value = {{1, 0, 0, 0}};
  int sign = 1;
  int expected = 1;
  s21_set_sign(&value, sign);
  int result = s21_get_sign(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_sign_2) {
  s21_decimal value = {{249999, 0, 0, 0}};
  int sign = 0;
  int expected = 0;
  s21_set_sign(&value, sign);
  int result = s21_get_sign(value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_bit_1) {
  int value = 0;
  int bit = 1;
  int expected = 0;
  int result = s21_get_bit(value, bit);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_bit_2) {
  int value = 4569;
  int bit = 0;
  int expected = 1;
  int result = s21_get_bit(value, bit);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_bit_1) {
  int value = 0;
  int bit = 1;
  int bit_value = 0;
  int expected = 0;
  int result = s21_set_bit(&value, bit, bit_value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_bit_2) {
  int value = 965485;
  int bit = 0;
  int bit_value = 1;
  int expected = 0;
  int result = s21_set_bit(&value, bit, bit_value);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_bit_decimal_1) {
  s21_decimal value = s21_decimal_zero();
  int bit = 1;
  int expected = 0;
  int result = s21_get_bit_decimal(value, bit);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_get_bit_decimal_2) {
  s21_decimal value = s21_decimal_one();
  int bit = 0;
  int expected = 1;
  int result = s21_get_bit_decimal(value, bit);
  ck_assert_int_eq(result, expected);
}
END_TEST

START_TEST(accessors_test_set_bit_decimal_1) {
  s21_decimal value = s21_decimal_zero();
  int result = s21_set_bit_decimal(&value, 0, 1);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 1);
}
END_TEST

Suite *s21_accessors_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_acccesors\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_accessors_core");
  tcase_add_test(tc_core, accessors_test_get_exponent_1);
  tcase_add_test(tc_core, accessors_test_get_exponent_2);
  tcase_add_test(tc_core, accessors_test_set_exponent_1);
  tcase_add_test(tc_core, accessors_test_set_exponent_2);
  tcase_add_test(tc_core, accessors_test_get_sign_1);
  tcase_add_test(tc_core, accessors_test_get_sign_2);
  tcase_add_test(tc_core, accessors_test_get_sign_3);
  tcase_add_test(tc_core, accessors_test_set_sign_1);
  tcase_add_test(tc_core, accessors_test_set_sign_2);
  tcase_add_test(tc_core, accessors_test_get_bit_1);
  tcase_add_test(tc_core, accessors_test_get_bit_2);
  tcase_add_test(tc_core, accessors_test_set_bit_1);
  tcase_add_test(tc_core, accessors_test_set_bit_2);
  tcase_add_test(tc_core, accessors_test_get_bit_decimal_1);
  tcase_add_test(tc_core, accessors_test_get_bit_decimal_2);
  tcase_add_test(tc_core, accessors_test_set_bit_decimal_1);
  suite_add_tcase(s, tc_core);
  return s;
}