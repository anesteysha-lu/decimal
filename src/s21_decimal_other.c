#include "s21_decimal_internal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int sign = 0;
  int scale = 0;
  if (result == NULL || s21_get_sign_scale(value, &sign, &scale)) {
    return 1;
  }

  s21_make_zero(result, 0);
  s21_delete_zero(&value, &scale);

  if (scale == 0) {
    s21_put_sign_scale(&value, s21_is_zero(value) ? 0 : sign, 0);
    s21_copy(value, result);
    return 0;
  }

  s21_decimal one = {{1, 0, 0, 0}};
  s21_decimal ost = {{0, 0, 0, 0}};
  int has_fraction = 0;
  for (int i = 0; i < scale; i++) {
    s21_10_div(&value, &ost);
    has_fraction = has_fraction || !s21_is_zero(ost);
  }

  if (sign && has_fraction) {
    s21_min_add(&value, one);
  }

  s21_put_sign_scale(&value, s21_is_zero(value) ? 0 : sign, 0);
  s21_copy(value, result);
  return 0;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  int sign = 0;
  int scale = 0;
  if (result == NULL || s21_get_sign_scale(value, &sign, &scale)) {
    return 1;
  }

  s21_make_zero(result, 0);
  s21_delete_zero(&value, &scale);

  if (scale == 0) {
    s21_put_sign_scale(&value, s21_is_zero(value) ? 0 : sign, 0);
    s21_copy(value, result);
    return 0;
  }

  s21_decimal one = {{1, 0, 0, 0}};
  s21_decimal ost = {{0, 0, 0, 0}};
  int round_digit = 0;
  int sticky = 0;

  for (int i = 0; i < scale; i++) {
    s21_10_div(&value, &ost);
    if (i + 1 == scale) {
      round_digit = ost.bits[0];
    } else if (!s21_is_zero(ost)) {
      sticky = 1;
    }
  }

  if (round_digit > 5 ||
      (round_digit == 5 &&
       (sticky || (((uint32_t)value.bits[0] & 1u) != 0)))) {
    s21_min_add(&value, one);
  }

  s21_put_sign_scale(&value, s21_is_zero(value) ? 0 : sign, 0);
  s21_copy(value, result);
  return 0;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int sign = 0;
  int scale = 0;
  if (result == NULL || s21_get_sign_scale(value, &sign, &scale)) {
    return 1;
  }

  s21_make_zero(result, 0);
  s21_delete_zero(&value, &scale);

  if (scale != 0) {
    s21_decimal ost = {{0, 0, 0, 0}};
    for (int i = 0; i < scale; i++) {
      s21_10_div(&value, &ost);
    }
  }

  s21_put_sign_scale(&value, s21_is_zero(value) ? 0 : sign, 0);
  s21_copy(value, result);
  return 0;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  if (result == NULL) {
    return 1;
  }

  s21_copy(value, result);
  result->bits[3] = result->bits[3] ^ 0x80000000;
  return 0;
}
