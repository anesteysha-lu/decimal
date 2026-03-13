#ifndef S21_DECIMAL_TEST_H
#define S21_DECIMAL_TEST_H

#include <check.h>
#include <math.h>
#include <stdint.h>

#include "s21_decimal.h"

s21_decimal s21_test_make_decimal(uint32_t low, uint32_t mid, uint32_t high,
                                  int scale, int sign);
void s21_test_assert_decimal_eq(s21_decimal actual, s21_decimal expected);

Suite *s21_arithmetic_suite(void);
Suite *s21_comparison_suite(void);
Suite *s21_convertors_suite(void);
Suite *s21_other_suite(void);

#endif
