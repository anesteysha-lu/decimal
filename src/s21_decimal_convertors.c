

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_decimal_internal.h"

/* LCOV_EXCL_START */
static int s21_convert_digit_count(uint64_t value) {
  int count = 1;
  while (value >= 10u) {
    value /= 10u;
    count++;
  }
  return count;
}

static int s21_convert_should_round_up(int round_digit, int sticky,
                                       uint64_t mantissa) {
  return round_digit > 5 ||
         (round_digit == 5 && (sticky || ((mantissa & 1u) != 0)));
}

static int s21_convert_big_mul_pow10(s21_decimal_big* value, int power) {
  s21_decimal_big ten = {{10, 0, 0, 0, 0, 0, 0}};

  if (value == NULL) {
    return 1;
  }

  for (int i = 0; i < power; i++) {
    s21_decimal_big result = {{0, 0, 0, 0, 0, 0, 0}};
    s21_big_mul(*value, ten, &result);
    s21_big_copy(result, value);
  }
  return s21_is_overfull(*value);
}
/* LCOV_EXCL_STOP */

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  if (dst == NULL) {
    return 1;
  }

  s21_make_zero(dst, 0);

  uint32_t magnitude = (src < 0) ? (uint32_t)(-(int64_t)src) : (uint32_t)src;
  dst->bits[0] = (int)magnitude;
  if (src < 0) {
    dst->bits[3] = (int)0x80000000u;
  }

  return 0;
}

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  if (dst == NULL) {
    return 1;
  }

  s21_make_zero(dst, 0);

  if (!isfinite(src)) {
    return 1;
  }

  if (src == 0.0f) {
    return 0;
  }

  int sign = signbit(src) ? 1 : 0;
  long double abs_src = fabsl((long double)src);
  const long double min_value = 1e-28L;
  const long double max_value = 79228162514264337593543950335.0L;

  if (abs_src < min_value || abs_src > max_value) {
    return 1;
  }

  char buffer[64] = {0};
  if (snprintf(buffer, sizeof(buffer), "%.30e", (double)abs_src) <= 0) {
    return 1;
  }

  char* exp_ptr = strchr(buffer, 'e');
  if (exp_ptr == NULL) {
    return 1;
  }

  int exp10 = (int)strtol(exp_ptr + 1, NULL, 10);
  char digits[32] = {0};
  int digits_count = 0;

  digits[digits_count++] = buffer[0];
  for (char* cursor = buffer + 2; cursor < exp_ptr; cursor++) {
    digits[digits_count++] = *cursor;
  }

  uint64_t mantissa = 0;
  for (int i = 0; i < 7; i++) {
    mantissa = mantissa * 10u + (uint64_t)(digits[i] - '0');
  }

  int round_digit = digits[7] - '0';
  int sticky = 0;
  for (int i = 8; i < digits_count; i++) {
    if (digits[i] != '0') {
      sticky = 1;
      break;
    }
  }

  if (s21_convert_should_round_up(round_digit, sticky, mantissa)) {
    mantissa++;
  }

  int significant_digits = s21_convert_digit_count(mantissa);
  if (significant_digits > 7) {
    mantissa /= 10u;
    exp10++;
    significant_digits = 7;
  }

  while (significant_digits > 1 && mantissa % 10u == 0) {
    mantissa /= 10u;
    significant_digits--;
  }

  int scale = 0;
  s21_decimal_big big_value = s21_big_64_to_bits(mantissa);
  int power = exp10 - (significant_digits - 1);

  if (power >= 0) {
    if (s21_convert_big_mul_pow10(&big_value, power)) {
      return 1;
    }
  } else {
    scale = -power;
    if (scale > 28) {
      int trim = scale - 28;
      int trim_digit = 0;
      int trim_sticky = 0;

      for (int i = 0; i < trim; i++) {
        int digit = (int)(mantissa % 10u);
        mantissa /= 10u;
        if (i + 1 == trim) {
          trim_digit = digit;
        } else if (digit != 0) {
          trim_sticky = 1;
        }
      }

      if (s21_convert_should_round_up(trim_digit, trim_sticky, mantissa)) {
        mantissa++;
      }

      if (mantissa == 0) {
        return 1;
      }

      scale = 28;
    }

    while (scale > 0 && mantissa % 10u == 0) {
      mantissa /= 10u;
      scale--;
    }

    big_value = s21_big_64_to_bits(mantissa);
  }

  if (s21_is_overfull(big_value)) {
    return 1;
  }

  *dst = s21_put_big_to_dec(big_value);
  s21_put_sign_scale(dst, sign, scale);
  return 0;
}

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  if (dst == NULL) {
    return 1;
  }

  *dst = 0;

  int sign = 0;
  int scale = 0;
  if (s21_get_sign_scale(src, &sign, &scale)) {
    return 1;
  }

  s21_decimal value = {{src.bits[0], src.bits[1], src.bits[2], 0}};
  for (int i = 0; i < scale; i++) {
    s21_decimal ost = {{0, 0, 0, 0}};
    s21_10_div(&value, &ost);
  }

  if (value.bits[1] != 0 || value.bits[2] != 0) {
    return 1;
  }

  uint32_t magnitude = (uint32_t)value.bits[0];
  if (sign) {
    if (magnitude > 0x80000000u) {
      return 1;
    }
    if (magnitude == 0x80000000u) {
      *dst = (int)0x80000000u;
    } else {
      *dst = -(int)magnitude;
    }
  } else {
    if (magnitude > (uint32_t)INT32_MAX) {
      return 1;
    }
    *dst = (int)magnitude;
  }

  return 0;
}

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  if (dst == NULL) {
    return 1;
  }

  *dst = 0.0f;

  int sign = 0;
  int scale = 0;
  if (s21_get_sign_scale(src, &sign, &scale)) {
    return 1;
  }

  long double value = (uint32_t)src.bits[0];
  value += (long double)(uint32_t)src.bits[1] * 4294967296.0L;
  value += (long double)(uint32_t)src.bits[2] * 18446744073709551616.0L;

  for (int i = 0; i < scale; i++) {
    value /= 10.0L;
  }

  if (sign) {
    value = -value;
  }

  *dst = (float)value;
  return 0;
}
