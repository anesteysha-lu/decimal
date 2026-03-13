#include "s21_decimal_internal.h"

int s21_is_greater(s21_decimal val1, s21_decimal val2) {
  int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int ret = 0;

  if (s21_is_zero(val1) && s21_is_zero(val2)) {
    return 0;
  }

  s21_get_sign_scale(val1, &sign1, &scale1);
  s21_get_sign_scale(val2, &sign2, &scale2);
  if (sign1 != sign2) {
    ret = !sign1 ? 1 : 0;
  } else {
    int greater = s21_abs_is_greater(val1, val2, scale1, scale2);
    ret = (greater ^ sign1) ? 1 : 0;
    if (s21_abs_is_equal(val1, val2, scale1, scale2)) {
      ret = 0;
    }
  }
  return ret;
}

int s21_is_equal(s21_decimal val1, s21_decimal val2) {
  int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int eq = 0;

  if (s21_is_zero(val1) && s21_is_zero(val2)) {
    return 1;
  }

  s21_get_sign_scale(val1, &sign1, &scale1);
  s21_get_sign_scale(val2, &sign2, &scale2);
  if (sign1 == sign2) {
    eq = s21_abs_is_equal(val1, val2, scale1, scale2);
  }
  return eq;
}

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2) && !s21_is_greater(value_1, value_2);
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_greater(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}
