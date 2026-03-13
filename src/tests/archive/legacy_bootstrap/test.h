#ifndef S21_DECIMAL_TEST_H
#define CHECK_HED

#define BUFFER 512

#include <check.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../internal/accessors.h"
#include "../internal/constructors.h"
#include "../internal/misc.h"
#include "../other/help_functions.h"
#include "../s21_decimal.h"
// fake div test (заглушка для пустой функции)
Suite *suite_div(void);
// arithmetic
Suite *add_suite0(void);
Suite *add_suite1(void);
Suite *add_suite2(void);
Suite *add_suite3(void);
Suite *add_suite4(void);
Suite *add_suite5(void);
Suite *add_suite6(void);
Suite *add_suite7(void);
Suite *add_suite8(void);
Suite *add_suite9(void);

Suite *sub_suite0(void);
Suite *sub_suite1(void);
Suite *sub_suite2(void);
Suite *sub_suite3(void);
Suite *sub_suite4(void);
Suite *sub_suite5(void);
Suite *sub_suite6(void);
Suite *sub_suite7(void);
Suite *sub_suite8(void);
Suite *sub_suite9(void);

Suite *mul_suite0(void);
Suite *mul_suite1(void);
Suite *mul_suite2(void);
Suite *mul_suite3(void);
Suite *mul_suite4(void);
Suite *mul_suite5(void);
Suite *mul_suite6(void);
Suite *mul_suite7(void);
Suite *mul_suite8(void);
Suite *mul_suite9(void);

// internal
Suite *s21_accessors_suite(void);
Suite *s21_misc_suite(void);

// comparison
Suite *is_less_suite1(void);
Suite *is_less_suite2(void);
Suite *is_less_suite3(void);
Suite *is_less_suite4(void);
Suite *is_less_suite5(void);
Suite *is_less_suite6(void);
Suite *is_less_suite7(void);
Suite *is_less_suite8(void);
Suite *is_less_suite9(void);
Suite *is_less_suite10(void);
Suite *is_less_suite11(void);
Suite *is_less_suite12(void);
Suite *is_less_suite13(void);
Suite *is_less_suite14(void);
Suite *is_less_suite15(void);
Suite *is_less_suite16(void);

Suite *is_equal_suite1(void);
Suite *is_equal_suite2(void);
Suite *is_equal_suite3(void);
Suite *is_equal_suite4(void);
Suite *is_equal_suite5(void);
Suite *is_equal_suite6(void);
Suite *is_equal_suite7(void);
Suite *is_equal_suite8(void);
Suite *is_equal_suite9(void);
Suite *is_equal_suite10(void);
Suite *is_equal_suite11(void);
Suite *is_equal_suite12(void);
Suite *is_equal_suite13(void);
Suite *is_equal_suite14(void);
Suite *is_equal_suite15(void);
Suite *is_equal_suite16(void);

Suite *is_less_or_equal_suite1(void);
Suite *is_less_or_equal_suite2(void);
Suite *is_less_or_equal_suite3(void);
Suite *is_less_or_equal_suite4(void);
Suite *is_less_or_equal_suite5(void);
Suite *is_less_or_equal_suite6(void);
Suite *is_less_or_equal_suite7(void);
Suite *is_less_or_equal_suite8(void);
Suite *is_less_or_equal_suite9(void);
Suite *is_less_or_equal_suite10(void);
Suite *is_less_or_equal_suite11(void);
Suite *is_less_or_equal_suite12(void);
Suite *is_less_or_equal_suite13(void);
Suite *is_less_or_equal_suite14(void);
Suite *is_less_or_equal_suite15(void);
Suite *is_less_or_equal_suite16(void);

Suite *is_greater_suite1(void);
Suite *is_greater_suite2(void);
Suite *is_greater_suite3(void);
Suite *is_greater_suite4(void);
Suite *is_greater_suite5(void);
Suite *is_greater_suite6(void);
Suite *is_greater_suite7(void);
Suite *is_greater_suite8(void);
Suite *is_greater_suite9(void);
Suite *is_greater_suite10(void);
Suite *is_greater_suite11(void);
Suite *is_greater_suite12(void);
Suite *is_greater_suite13(void);
Suite *is_greater_suite14(void);
Suite *is_greater_suite15(void);
Suite *is_greater_suite16(void);

Suite *is_greater_or_equal_suite1(void);
Suite *is_greater_or_equal_suite2(void);
Suite *is_greater_or_equal_suite3(void);
Suite *is_greater_or_equal_suite4(void);
Suite *is_greater_or_equal_suite5(void);
Suite *is_greater_or_equal_suite6(void);
Suite *is_greater_or_equal_suite7(void);
Suite *is_greater_or_equal_suite8(void);
Suite *is_greater_or_equal_suite9(void);
Suite *is_greater_or_equal_suite10(void);
Suite *is_greater_or_equal_suite11(void);
Suite *is_greater_or_equal_suite12(void);
Suite *is_greater_or_equal_suite13(void);
Suite *is_greater_or_equal_suite14(void);
Suite *is_greater_or_equal_suite15(void);
Suite *is_greater_or_equal_suite16(void);

Suite *is_not_equal_suite1(void);
Suite *is_not_equal_suite2(void);
Suite *is_not_equal_suite3(void);
Suite *is_not_equal_suite4(void);
Suite *is_not_equal_suite5(void);
Suite *is_not_equal_suite6(void);
Suite *is_not_equal_suite7(void);
Suite *is_not_equal_suite8(void);
Suite *is_not_equal_suite9(void);
Suite *is_not_equal_suite10(void);
Suite *is_not_equal_suite11(void);
Suite *is_not_equal_suite12(void);
Suite *is_not_equal_suite13(void);
Suite *is_not_equal_suite14(void);
Suite *is_not_equal_suite15(void);
Suite *is_not_equal_suite16(void);

// convertors
Suite *s21_convertors_fitd_suite(void);
Suite *s21_convertors_fdti_suite(void);
Suite *s21_convertors_fdtf_suite(void);
Suite *s21_convertors_fftd_suite(void);

// other
Suite *s21_negate_suite(void);
Suite *s21_other_suite(void);

// Количество случайных тестов одного типа
#define NUM_RANDOM_TEST 25

int s21_random_int(int min, int max);
int test_decimal_get_sign(s21_decimal value);
int test_decimal_get_power(s21_decimal value);
int test_is_correct_decimal(s21_decimal decimal);
int test_decimal_is_full_equal(s21_decimal value_1, s21_decimal value_2);

typedef union float_cast_test {
  float f;
  struct {
    uint32_t mantisa : 23;
    uint32_t exponent : 8;
    uint32_t sign : 1;
  } parts;
  uint32_t bytes;
  int int32_bytes;
} float_cast_test;

#define TEST_OTHER_OK 0
#define TEST_OTHER_ERROR 1

#define TEST_CONVERSION_OK 0
#define TEST_CONVERSION_ERROR 1

#define TEST_ARITHMETIC_OK 0
#define TEST_ARITHMETIC_BIG 1
#define TEST_ARITHMETIC_SMALL 2
#define TEST_ARITHMETIC_ZERO_DIV 3

Suite *suite_core();

void test_add(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_add_fail(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_sub(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_sub_fail(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_mul(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check);
void test_mul_fail1(s21_decimal decimal1, s21_decimal decimal2, int code_check);
void test_mul_fail2(s21_decimal decimal1, s21_decimal decimal2,
                    s21_decimal decimal_check, int code_check);
void test_is_less(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_is_equal(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_is_less_or_equal(s21_decimal decimal1, s21_decimal decimal2,
                           int check);
void test_is_greater(s21_decimal decimal1, s21_decimal decimal2, int check);
void test_is_greater_or_equal(s21_decimal decimal1, s21_decimal decimal2,
                              int check);
void test_is_not_equal(s21_decimal decimal1, s21_decimal decimal2, int check);

#endif  // S21_DECIMAL_TEST_H