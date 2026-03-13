#include "../test.h"

START_TEST(test_from_float_to_decimal_1) {
  s21_decimal value;
  int src = 12345;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 12345);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq(value.bits[3], 0);

  int dst;
  result = s21_from_decimal_to_int(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, 12345);
}
END_TEST

START_TEST(test_from_decimal_to_int_2) {
  int y = 0, code = 3, rnd = rand();
  s21_decimal test = {{rnd, 0, 0, 0}};

  code = s21_from_decimal_to_int(test, &y);
  ck_assert_int_eq(rnd, y);
  ck_assert_int_eq(code, 0);

  test.bits[3] |= (1u << 31);
  code = s21_from_decimal_to_int(test, &y);
  ck_assert_int_eq((rnd * -1), y);
  ck_assert_int_eq(code, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_3) {
  int y = 0, code = 3, rnd = 1u << 31;
  s21_decimal test = {{rnd, 0, 0, 1u << 31}};

  code = s21_from_decimal_to_int(test, &y);
  ck_assert_int_eq(rnd, y);
  ck_assert_int_eq(code, 0);

  test.bits[3] |= (1u << 31);
  code = s21_from_decimal_to_int(test, &y);
  ck_assert_int_eq((rnd * -1), y);
  ck_assert_int_eq(code, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_4) {
  float y = 875.45612345;
  int answer;
  s21_decimal test = {{0, 0, 0, 0}};
  s21_from_float_to_decimal(y, &test);
  int code = s21_from_decimal_to_int(test, &answer);
  ck_assert_int_eq(code, 0);
  ck_assert_int_eq(875, answer);
}
END_TEST

START_TEST(test_from_decimal_to_int_5) {
  s21_decimal value;
  int src = 0;
  int result = s21_from_int_to_decimal(src, &value);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(value.bits[0], 0);
  ck_assert_int_eq(value.bits[1], 0);
  ck_assert_int_eq(value.bits[2], 0);
  ck_assert_int_eq(value.bits[3], 0);

  int dst;
  result = s21_from_decimal_to_int(value, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_int_eq(dst, 0);
}
END_TEST

START_TEST(test_from_decimal_to_int_6) {
  int result = s21_from_float_to_decimal(123.45f, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_7) {
  int result = -2147483645;
  s21_decimal *wrong_pointer = NULL;
  int error_res = 1;

  ck_assert_int_eq(s21_from_int_to_decimal(result, wrong_pointer), error_res);
}
END_TEST

START_TEST(test_from_decimal_to_int_8) {
  s21_decimal src = {{0, 0, 0, 0}};
  int result = s21_from_decimal_to_int(src, NULL);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_from_decimal_to_int_9) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001E0000}};
  int dst;
  int result = s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(result, 1);
}
END_TEST

Suite *s21_convertors_fdti_suite(void) {
  Suite *s;
  s = suite_create("\033[33ms21_convertors_dfti\033[0m");

  TCase *tc_core;
  tc_core = tcase_create("s21_convertors_core");
  tcase_add_test(tc_core, test_from_float_to_decimal_1);
  tcase_add_test(tc_core, test_from_decimal_to_int_2);
  tcase_add_test(tc_core, test_from_decimal_to_int_3);
  tcase_add_test(tc_core, test_from_decimal_to_int_4);
  tcase_add_test(tc_core, test_from_decimal_to_int_5);
  tcase_add_test(tc_core, test_from_decimal_to_int_6);
  tcase_add_test(tc_core, test_from_decimal_to_int_7);
  tcase_add_test(tc_core, test_from_decimal_to_int_8);
  tcase_add_test(tc_core, test_from_decimal_to_int_9);
  suite_add_tcase(s, tc_core);
  return s;
}