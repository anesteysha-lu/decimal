#include "../test.h"

START_TEST(test_from_float_to_decimal_1) {
  s21_decimal zero = {{0, 0, 0, 0}};
  float result = 0.;
  float src = -1.234567;
  float admission = 0.001;
  int code = s21_from_float_to_decimal(src, &zero);
  ck_assert_int_eq(0, code);

  code = s21_from_decimal_to_float(zero, &result);
  ck_assert_int_eq(0, code);

  ck_assert_float_eq_tol(result, src, admission);
}
END_TEST

START_TEST(test_from_float_to_decimal_2) {
  s21_decimal zero = {{0, 0, 0, 0}};
  float result = 0.;
  float src = 1.234567;
  float admission = 0.001;
  int code = s21_from_float_to_decimal(src, &zero);
  ck_assert_int_eq(0, code);

  code = s21_from_decimal_to_float(zero, &result);
  ck_assert_int_eq(0, code);

  ck_assert_float_eq_tol(result, src, admission);
}
END_TEST

START_TEST(test_from_float_to_decimal_3) {
  s21_decimal zero = {{0, 0, 0, 0}};
  float result = 0.;
  float src = 1.2345678;
  float admission = 0.001;
  int code = s21_from_float_to_decimal(src, &zero);
  ck_assert_int_eq(0, code);

  code = s21_from_decimal_to_float(zero, &result);
  ck_assert_int_eq(0, code);

  ck_assert_float_eq_tol(result, src, admission);
}
END_TEST

START_TEST(test_from_float_to_decimal_4) {
  s21_decimal zero = {{0, 0, 0, 0}};
  float result = 0.;
  float src = -1.2345678;
  float admission = 0.001;
  int code = s21_from_float_to_decimal(src, &zero);
  ck_assert_int_eq(0, code);

  code = s21_from_decimal_to_float(zero, &result);
  ck_assert_int_eq(0, code);

  ck_assert_float_eq_tol(result, src, admission);
}
END_TEST

START_TEST(test_from_float_to_decimal_5) {
  float src = 989989898989898989898989898989898989898.9;
  s21_decimal result = {{0, 0, 0, 0}};
  int code = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(code, 1);
}

START_TEST(test_from_float_to_decimal_6) {
  float src = 9899898989898989898989898989898989.9f;
  s21_decimal result = {{0, 0, 0, 0}};
  int code = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(code, 1);
}

START_TEST(test_from_float_to_decimal_7) {
  float src = -1.91731719E-25;
  s21_decimal result;

  int code = s21_from_float_to_decimal(src, &result);
  ck_assert_int_eq(code, 0);
}

START_TEST(test_from_float_to_decimal_8) {
  float src = 1.234567;
  int code = s21_from_float_to_decimal(src, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_from_float_to_decimal_9) {
  s21_decimal result = {{0, 0, 0, 0}};
  float src = (float)UINT_MAX + 1.0f;
  int code = s21_from_float_to_decimal(src, &result);
  float back = 0.0f;

  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(s21_from_decimal_to_float(result, &back), 0);
  ck_assert_float_eq_tol(back, src, 1000.0f);
}
END_TEST

Suite *s21_convertors_fftd_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_convertors_fftd\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_convertors_core");
  tcase_add_test(tc_core, test_from_float_to_decimal_1);
  tcase_add_test(tc_core, test_from_float_to_decimal_2);
  tcase_add_test(tc_core, test_from_float_to_decimal_3);
  tcase_add_test(tc_core, test_from_float_to_decimal_4);
  tcase_add_test(tc_core, test_from_float_to_decimal_5);
  tcase_add_test(tc_core, test_from_float_to_decimal_6);
  tcase_add_test(tc_core, test_from_float_to_decimal_7);
  tcase_add_test(tc_core, test_from_float_to_decimal_8);
  tcase_add_test(tc_core, test_from_float_to_decimal_9);
  suite_add_tcase(s, tc_core);
  return s;
}
