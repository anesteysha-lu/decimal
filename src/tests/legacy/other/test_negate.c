#include "../test.h"

START_TEST(other_test_negate_1) {
  s21_decimal value = {{1, 0, 0, 0}};
  s21_decimal *result = NULL;
  int expected = 1;
  int _result = s21_negate(value, result);
  ck_assert_int_eq(_result, expected);
}
END_TEST

Suite *s21_negate_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_negate\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_negate_core");
  tcase_add_test(tc_core, other_test_negate_1);
  suite_add_tcase(s, tc_core);
  return s;
}
