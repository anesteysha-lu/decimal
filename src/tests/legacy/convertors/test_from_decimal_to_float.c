#include "../test.h"

START_TEST(test_from_float_to_decimal_1) {
  s21_decimal value;
  float dst;
  int result;
  value.bits[0] = 1234567;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0;
  value.bits[3] = 7 << 16;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 0.1234567);
}
END_TEST

START_TEST(test_from_decimal_to_float_2) {
  s21_decimal value;
  float dst;
  int result;

  // Тест для отрицательного числа
  value.bits[0] = 12345;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0x80000000;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, -12345.0);
}
END_TEST

START_TEST(test_from_decimal_to_float_3) {
  s21_decimal value;
  float dst;
  int result;

  // Тест для нулевого значения
  value.bits[0] = 0;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 0.0);
}
END_TEST

START_TEST(test_from_decimal_to_float_4) {
  s21_decimal value;
  float dst;
  int result;

  // Тест для отрицательного нулевого значения
  value.bits[0] = 0;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0x80000000;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, -0.0);
}
END_TEST

START_TEST(test_from_decimal_to_float_5) {
  s21_decimal value;
  float dst;
  int result;

  // Тест для максимального значения
  value.bits[0] = INT_MAX;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, (float)INT_MAX);
}
END_TEST

START_TEST(test_from_decimal_to_float_6) {
  s21_decimal value;
  float dst;
  int result;

  // Тест для невалидного значения
  value.bits[0] = 0;
  value.bits[1] = 0;
  value.bits[2] = 0;
  value.bits[3] = 0x7FFFFFFF;
  result = s21_from_decimal_to_float(value, &dst);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_from_decimal_to_float_7) {
  s21_decimal value = {{0, 0, 0, 0}};
  int result;

  // Тест для NULL указателя
  result = s21_from_decimal_to_float(value, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

Suite *s21_convertors_fdtf_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_convertors_fdtf\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_convertors_core");
  tcase_add_test(tc_core, test_from_float_to_decimal_1);
  tcase_add_test(tc_core, test_from_decimal_to_float_2);
  tcase_add_test(tc_core, test_from_decimal_to_float_3);
  tcase_add_test(tc_core, test_from_decimal_to_float_4);
  tcase_add_test(tc_core, test_from_decimal_to_float_5);
  tcase_add_test(tc_core, test_from_decimal_to_float_6);
  tcase_add_test(tc_core, test_from_decimal_to_float_7);
  suite_add_tcase(s, tc_core);
  return s;
}
