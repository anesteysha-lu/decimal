#include "s21_decimal_internal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
        int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int error = 0;
  error = s21_get_sign_scale(value_1, &sign1, &scale1);
  error += s21_get_sign_scale(value_2, &sign2, &scale2);
  if (error || result == NULL) {
    return 1;
  }
  s21_decimal_big bcel1 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big bcel2 = {{0, 0, 0, 0, 0, 0, 0}};
  if (scale1) {
    s21_delete_zero(&value_1, &scale1);
  }
  if (scale2) {
    s21_delete_zero(&value_2, &scale2);
  }
  if (sign1 == sign2) {
    s21_put_in_big(value_1, &bcel1);
    s21_put_in_big(value_2, &bcel2);
    if (scale1 || scale2) {
      s21_big_make_one_scale(&bcel1, &bcel2, &scale1, scale2);
      s21_big_add(&bcel1, bcel2);
      error = s21_if_mantis_full(&bcel1, &scale1);
      if (error) {
        return sign1 ? 2 : 1;
      }
    } else {
      s21_big_add(&bcel1, bcel2);
      error = s21_is_overfull(bcel1);
      if (error) {
        return sign1 ? 2 : 1;
      }
    }
    *result = s21_put_big_to_dec(bcel1);
    s21_delete_zero(result, &scale1);
    s21_put_sign_scale(result, sign1, scale1);
  } else {
    int max = s21_abs_is_greater(value_1, value_2, scale1, scale2);
    if (!max) {
      s21_change_beetwen(&value_1, &value_2);
      int buf = scale1;
      scale1 = scale2;
      scale2 = buf;
      buf = sign1;
      sign1 = sign2;
      sign2 = buf;
    }
    s21_put_in_big(value_1, &bcel1);
    s21_put_in_big(value_2, &bcel2);
    if (scale1 || scale2) {
      s21_big_make_one_scale(&bcel1, &bcel2, &scale1, scale2);
      s21_big_sub(&bcel1, bcel2);
      error = s21_if_mantis_full(&bcel1, &scale1);
      if (error) {
        return sign1 ? 2 : 1;
      }
    } else {
      s21_big_sub(&bcel1, bcel2);
      error = s21_is_overfull(bcel1);
      if (error) {
        return sign1 ? 2 : 1;
      }
    }
    *result = s21_put_big_to_dec(bcel1);
    s21_delete_zero(result, &scale1);
    s21_put_sign_scale(result, sign1, scale1);
  }
  return 0;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int error = 0;
  error = s21_get_sign_scale(value_1, &sign1, &scale1);
  error += s21_get_sign_scale(value_2, &sign2, &scale2);
  if (error || result == NULL) {
    return 1;
  }
  sign2 = (sign2) ? 0 : 1;
  s21_put_sign_scale(&value_2, sign2, -1);
  error = s21_add(value_1, value_2, result);
  return error;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int result_scale = 0;
  int error = 0;
  int trimmed_non_zero = 0;
  error = s21_get_sign_scale(value_1, &sign1, &scale1);
  error += s21_get_sign_scale(value_2, &sign2, &scale2);
  if (error || result == NULL) {
    return 1;
  }
  s21_make_zero(result, 0);
  if (sign1 != sign2) {
    sign1 = 1;
  } else {
    sign1 = 0;
  }
  if (s21_is_zero(value_1) || s21_is_zero(value_2)) {
    return 0;
  }
  s21_decimal_big val1 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big val2 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big res = {{0, 0, 0, 0, 0, 0, 0}};

  s21_delete_zero(&value_1, &scale1);
  s21_delete_zero(&value_2, &scale2);
  result_scale = scale1 + scale2;
  s21_put_sign_scale(&value_1, -1, scale1);
  s21_put_sign_scale(&value_2, -1, scale2);
  s21_put_in_big(value_1, &val1);
  s21_put_in_big(value_2, &val2);
  s21_big_mul(val1, val2, &res);
  if (result_scale > 28) {
    int cut_scale = result_scale - 28;
    int round_digit = 0;
    int sticky = 0;
    for (int i = 0; i < cut_scale; i++) {
      s21_decimal_big ost = {{0, 0, 0, 0, 0, 0, 0}};
      s21_big_10_div(&res, &ost);
      if (i + 1 == cut_scale) {
        round_digit = ost.bits[0];
      } else if (ost.bits[0] != 0) {
        sticky = 1;
      }
      trimmed_non_zero = trimmed_non_zero || (ost.bits[0] != 0);
    }
    result_scale = 28;
    if (round_digit > 5 ||
        (round_digit == 5 && (sticky || (((uint32_t)res.bits[0] & 1u) != 0)))) {
      uint64_t carry = 1;
      for (int i = 0; i < 6; i++) {
        uint64_t sum = (uint32_t)res.bits[i] + carry;
        res.bits[i] = (int)(uint32_t)sum;
        carry = sum >> 32;
        if (!carry) {
          break;
        }
      }
    }
    if (trimmed_non_zero && s21_big_is_zero(res)) {
      s21_make_zero(result, 0);
      s21_put_sign_scale(result, 0, 28);
      return 2;
    }
  }
  if (result_scale) {
    error = s21_if_mantis_full(&res, &result_scale);
    if (error) {
      return sign1 ? 2 : 1;
    }
  } else {
    error = s21_is_overfull(res);
    if (error) {
      return sign1 ? 2 : 1;
    }
  }
  *result = s21_put_big_to_dec(res);
  s21_delete_zero(result, &result_scale);
  s21_put_sign_scale(result, sign1, result_scale);

  return 0;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int sign1 = 0;
  int sign2 = 0;
  int scale1 = 0;
  int scale2 = 0;
  int error = 0;
  error = s21_get_sign_scale(value_1, &sign1, &scale1);
  error += s21_get_sign_scale(value_2, &sign2, &scale2);
  if (error || result == NULL) {
    return 1;
  }
  s21_make_zero(result, 0);
  if (s21_is_zero(value_2)) {
    return 3;
  }
  if (s21_is_zero(value_1)) {
    return 0;
  }
  int sign = (sign1 != sign2) ? 1 : 0;
  int res_scale = 0;
  int round_up = 0;
  s21_decimal_big val1 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big val2 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big quot = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big rest = {{0, 0, 0, 0, 0, 0, 0}};
  s21_put_in_big(value_1, &val1);
  s21_put_in_big(value_2, &val2);
  val1.bits[6] = 0;
  val2.bits[6] = 0;
  if (scale1 != scale2) {
    s21_big_make_one_scale(&val1, &val2, &scale1, scale2);
  }
  for (int bit = 191; bit >= 0; --bit) {
    uint32_t carry = 0;
    for (int i = 0; i < 6; i++) {
      uint32_t cur = (uint32_t)rest.bits[i];
      uint32_t next_carry = cur >> 31;
      rest.bits[i] = (int)((cur << 1) | carry);
      carry = next_carry;
    }
    int word = bit / 32;
    int off = bit % 32;
    uint32_t abit = ((uint32_t)val1.bits[word] >> off) & 1u;
    rest.bits[0] = (int)(((uint32_t)rest.bits[0] & ~1u) | abit);
    int cmp = 0;
    for (int i = 5; i >= 0; i--) {
      uint32_t rv = (uint32_t)rest.bits[i];
      uint32_t bv = (uint32_t)val2.bits[i];
      if (rv > bv) {
        cmp = 1;
        break;
      }
      if (rv < bv) {
        cmp = -1;
        break;
      }
    }
    if (cmp >= 0) {
      uint64_t borrow = 0;
      for (int i = 0; i < 6; i++) {
        uint64_t rv = (uint32_t)rest.bits[i];
        uint64_t bv = (uint32_t)val2.bits[i];
        uint64_t sub = rv - bv - borrow;
        rest.bits[i] = (int)(uint32_t)sub;
        borrow = (rv < bv + borrow) ? 1 : 0;
      }
      quot.bits[word] = (int)((uint32_t)quot.bits[word] | (1u << off));
    }
  }
  while (res_scale < 28 && !s21_big_is_zero(rest)) {
    uint64_t carry = 0;
    for (int i = 0; i < 6; i++) {
      uint64_t cur = (uint32_t)rest.bits[i];
      uint64_t prod = cur * 10u + carry;
      rest.bits[i] = (int)(uint32_t)prod;
      carry = prod >> 32;
    }
    int digit = 0;
    while (digit < 10) {
      int cmp = 0;
      for (int i = 5; i >= 0; i--) {
        uint32_t rv = (uint32_t)rest.bits[i];
        uint32_t bv = (uint32_t)val2.bits[i];
        if (rv > bv) {
          cmp = 1;
          break;
        }
        if (rv < bv) {
          cmp = -1;
          break;
        }
      }
      if (cmp < 0) {
        break;
      }
      uint64_t borrow = 0;
      for (int i = 0; i < 6; i++) {
        uint64_t rv = (uint32_t)rest.bits[i];
        uint64_t bv = (uint32_t)val2.bits[i];
        uint64_t sub = rv - bv - borrow;
        rest.bits[i] = (int)(uint32_t)sub;
        borrow = (rv < bv + borrow) ? 1 : 0;
      }
      digit++;
    }

    carry = digit;
    for (int i = 0; i < 6; i++) {
      uint64_t cur = (uint32_t)quot.bits[i];
      uint64_t prod = cur * 10u + carry;
      quot.bits[i] = (int)(uint32_t)prod;
      carry = prod >> 32;
    }
    if (carry) {
      return sign ? 2 : 1;
    }
    res_scale++;
  }

  if (!s21_big_is_zero(rest)) {
    uint64_t carry = 0;
    for (int i = 0; i < 6; i++) {
      uint64_t cur = (uint32_t)rest.bits[i];
      uint64_t prod = cur * 10u + carry;
      rest.bits[i] = (int)(uint32_t)prod;
      carry = prod >> 32;
    }

    int next_digit = 0;
    while (next_digit < 10) {
      int cmp = 0;
      for (int i = 5; i >= 0; i--) {
        uint32_t rv = (uint32_t)rest.bits[i];
        uint32_t bv = (uint32_t)val2.bits[i];
        if (rv > bv) {
          cmp = 1;
          break;
        }
        if (rv < bv) {
          cmp = -1;
          break;
        }
      }
      if (cmp < 0) {
        break;
      }

      uint64_t borrow = 0;
      for (int i = 0; i < 6; i++) {
        uint64_t rv = (uint32_t)rest.bits[i];
        uint64_t bv = (uint32_t)val2.bits[i];
        uint64_t sub = rv - bv - borrow;
        rest.bits[i] = (int)(uint32_t)sub;
        borrow = (rv < bv + borrow) ? 1 : 0;
      }
      next_digit++;
    }

    if (next_digit > 5) {
      round_up = 1;
    } else if (next_digit == 5) {
      round_up = !s21_big_is_zero(rest) || (((uint32_t)quot.bits[0] & 1u) != 0);
    }
  }

  if (round_up) {
    uint64_t carry = 1;
    for (int i = 0; i < 6; i++) {
      uint64_t sum = (uint32_t)quot.bits[i] + carry;
      quot.bits[i] = (int)(uint32_t)sum;
      carry = sum >> 32;
      if (!carry) {
        break;
      }
    }
    if (carry) {
      return sign ? 2 : 1;
    }
  }

  error = s21_if_mantis_full(&quot, &res_scale);
  if (error) {
    return sign ? 2 : 1;
  }

  *result = s21_put_big_to_dec(quot);
  s21_delete_zero(result, &res_scale);
  s21_put_sign_scale(result, sign, res_scale);
  return 0;
}
