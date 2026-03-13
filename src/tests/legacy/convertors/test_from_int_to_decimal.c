#include "../test.h"

START_TEST(test_from_int_to_decimal_1) {  // верно
  s21_decimal value;
  int src = 12345;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 12345);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq(value.bits[3], 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_2) {
  int x = rand();
  s21_decimal expected = {{x, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};

  s21_from_int_to_decimal(x, &result);

  ck_assert_int_eq(expected.bits[0], result.bits[0]);
}
END_TEST

START_TEST(test_from_int_to_decimal_3) {  // верно
  s21_decimal value;
  int src = 0;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 0);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq(value.bits[3], 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_4) {  // верно
  s21_decimal value;
  int src = INT_MAX;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], INT_MAX);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq(value.bits[3], 0);
}
END_TEST

START_TEST(test_from_int_to_decimal_5) {
  s21_decimal value;
  int src = -12345;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 12345);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq((unsigned int)value.bits[3], 0x80000000);  // Установка знака
}
END_TEST

START_TEST(test_from_int_to_decimal_6) {  // верно
  int result = s21_from_int_to_decimal(12345, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

Suite *s21_convertors_fitd_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_convertors_fitd\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_convertors_core");
  tcase_add_test(tc_core, test_from_int_to_decimal_1);
  tcase_add_test(tc_core, test_from_int_to_decimal_2);
  tcase_add_test(tc_core, test_from_int_to_decimal_3);
  tcase_add_test(tc_core, test_from_int_to_decimal_4);
  tcase_add_test(tc_core, test_from_int_to_decimal_5);
  tcase_add_test(tc_core, test_from_int_to_decimal_6);
  suite_add_tcase(s, tc_core);
  return s;
}
