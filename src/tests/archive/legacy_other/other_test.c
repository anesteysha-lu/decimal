#include <check.h>

#include "../test.h"

START_TEST(floor_decimal_test_1) {
  float value = 3.7f, expected = 3.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_2) {
  float value = -5.9f, expected = -6.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_3) {
  float value = 0.0f, expected = 0.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_4) {
  float value = 1.999999f, expected = 1.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_5) {
  float value = -0.0001f, expected = -1.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_6) {
  int value = 42, expected = 42, result_int = 0;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_int_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_int(dec_result, &result_int);

  ck_assert_int_eq(result_int, expected);
}
END_TEST

START_TEST(floor_decimal_test_7) {
  float value = -123.456f, expected = -124.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(floor_decimal_test_8) {
  float value = 987654321.12345f, expected = 987654321.0f, result_float = 0.0f;
  s21_decimal dec_input = {{0, 0, 0, 0}}, dec_result = {{0, 0, 0, 0}};

  s21_from_float_to_decimal(value, &dec_input);
  s21_floor(dec_input, &dec_result);
  s21_from_decimal_to_float(dec_result, &result_float);

  ck_assert_float_eq(result_float, expected);
}
END_TEST

START_TEST(round_decimal_test_1) {
  s21_decimal value = {{148, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{15, 0, 0, 0}};
  setDecimalScale(&value, 1);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST

/*START_TEST(round_decimal_test_2) {
  s21_decimal value = {{73, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{7, 0, 0, 0}};
  s21_get_sign(&value, 1);
  s21_get_sign(&expected, 1);
  setDecimalScale(&value, 1);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST*/

START_TEST(round_decimal_test_3) {
  s21_decimal value = {{9999995, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{1000000, 0, 0, 0}};
  setDecimalScale(&value, 1);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST

/*START_TEST(round_decimal_test_4) {
  s21_decimal value = {{999, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{1, 0, 0, 0}};
  s21_get_sign(&value, 1);
  s21_get_sign(&expected, 1);
  setDecimalScale(&value, 3);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST*/

START_TEST(round_decimal_test_5) {
  s21_decimal value = {{49, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{0, 0, 0, 0}};
  setDecimalScale(&value, 2);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST

START_TEST(round_decimal_test_6) {
  s21_decimal value = {{123456789, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{123, 0, 0, 0}};
  setDecimalScale(&value, 6);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST

/*START_TEST(round_decimal_test_7) {
  s21_decimal value = {{123999, 0, 0, 0}}, result = {{0, 0, 0, 0}},
              expected = {{124, 0, 0, 0}};
  s21_get_sign(&value, 1);
  s21_get_sign(&expected, 1);
  setDecimalScale(&value, 3);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, OK);

  int is_equal = (memcmp(&result, &expected, sizeof(s21_decimal)) == 0);
  ck_assert_int_eq(is_equal, 1);
}
END_TEST*/

START_TEST(round_decimal_test_8) {
  s21_decimal value = {{-1, -1, -1, 0}}, result = {{0, 0, 0, 0}};
  setDecimalScale(&value, 30);

  int code = s21_round(value, &result);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(truncate_decimal_test_1) {
  s21_decimal value = {{123456, 0, 0, 0x00000000}};
  s21_decimal result = {{0}};
  s21_decimal expected = {{123456, 0, 0, 0x00000000}};

  s21_truncate(value, &result);

  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(truncate_decimal_test_2) {
  s21_decimal value = {{123456, 0, 0, 0x80000000}};
  s21_decimal result = {{0}};
  s21_decimal expected = {{123456, 0, 0, 0x80000000}};

  s21_truncate(value, &result);

  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(truncate_decimal_test_3) {
  s21_decimal value = {{0, 0, 0, 0x00000000}};
  s21_decimal result = {{0}};
  s21_decimal expected = {{0, 0, 0, 0x00000000}};

  s21_truncate(value, &result);

  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

START_TEST(truncate_decimal_test_4) {
  s21_decimal value = {{123456, 0, 0, 0x00000000}};
  s21_decimal result = {{0}};
  s21_decimal expected = {{123456, 0, 0, 0x00000000}};

  s21_truncate(value, &result);

  ck_assert_mem_eq(&result, &expected, sizeof(s21_decimal));
}
END_TEST

Suite *s21_other_suite() {
  Suite *suite = suite_create("Decimal Creation Tests");
  TCase *test_case = tcase_create("Decimal Creation");

  tcase_add_test(test_case, floor_decimal_test_1);
  tcase_add_test(test_case, floor_decimal_test_2);
  tcase_add_test(test_case, floor_decimal_test_3);
  tcase_add_test(test_case, floor_decimal_test_4);
  tcase_add_test(test_case, floor_decimal_test_5);
  tcase_add_test(test_case, floor_decimal_test_6);
  tcase_add_test(test_case, floor_decimal_test_7);
  tcase_add_test(test_case, floor_decimal_test_8);

  tcase_add_test(test_case, round_decimal_test_1);
  //  tcase_add_test(test_case, round_decimal_test_2);
  tcase_add_test(test_case, round_decimal_test_3);
  //  tcase_add_test(test_case, round_decimal_test_4);
  tcase_add_test(test_case, round_decimal_test_5);
  tcase_add_test(test_case, round_decimal_test_6);
  //  tcase_add_test(test_case, round_decimal_test_7);
  tcase_add_test(test_case, round_decimal_test_8);

  tcase_add_test(test_case, truncate_decimal_test_1);
  tcase_add_test(test_case, truncate_decimal_test_2);
  tcase_add_test(test_case, truncate_decimal_test_3);
  tcase_add_test(test_case, truncate_decimal_test_4);

  suite_add_tcase(suite, test_case);
  return suite;
}
