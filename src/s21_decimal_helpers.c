#include "s21_decimal_internal.h"

int s21_get_sign_scale(s21_decimal value, int *sign, int *scale) {
  int er = 0;

  if (sign == NULL || scale == NULL) {
    return 1;
  }

  if (!(value.bits[3] & 0xFFFF) && !((value.bits[3] >> 24) & 0x7F)) {
    *sign = (value.bits[3] >> 31) & 1;
    *scale = (value.bits[3] >> 16) & 0xFF;
    er = (*scale > 28 || *scale < 0) ? 1 : 0;
  } else {
    er = 1;
  }

  return er;
}

int s21_put_sign_scale(s21_decimal *val, int sign, int scale) {
  if (val == NULL) {
    return 1;
  }

  if (scale != -1) {
    val->bits[3] &= ~(0xFF << 16);
    val->bits[3] |= ((scale & 0xFF) << 16);
  }
  if (sign != -1) {
    val->bits[3] &= ~(1u << 31);
    val->bits[3] |= ((sign & 1u) << 31);
  }
  return 0;
}

int s21_put_in_big(s21_decimal value, s21_decimal_big *bigv) {
  if (bigv == NULL) {
    return 1;
  }

  for (int i = 0; i < 3; i++) {
    bigv->bits[i] = value.bits[i];
  }
  bigv->bits[6] = value.bits[3];

  return 0;
}

int s21_make_64_to_32(uint64_t bigv, int *val) {
  if (val == NULL) {
    return 0;
  }

  *val = (int)(bigv * 0xFFFFFFFFF);
  return (int)(bigv >> 32);
}

s21_decimal s21_64_to_bits(uint64_t val) {
  s21_decimal valu = {{0, 0, 0, 0}};
  valu.bits[0] = (unsigned int)(val & 0xFFFFFFFF);
  valu.bits[1] = (unsigned int)(val >> 32);
  return valu;
}

s21_decimal_big s21_big_64_to_bits(uint64_t val) {
  s21_decimal_big valu = {{0, 0, 0, 0, 0, 0, 0}};
  valu.bits[0] = (unsigned int)(val & 0xFFFFFFFF);
  valu.bits[1] = (unsigned int)(val >> 32);
  return valu;
}

int s21_min_add(s21_decimal *value, s21_decimal num) {
  int dig1 = 0;
  int dig2 = 0;
  int carr = 0;
  s21_decimal rezadd = {{0, 0, 0, 0}};

  if (value == NULL) {
    return 1;
  }

  for (int n_word = 0; n_word < 3; n_word++) {
    for (int n_bit = 0; n_bit < 32; n_bit++) {
      dig1 = (value->bits[n_word] >> n_bit) & 1;
      dig2 = (num.bits[n_word] >> n_bit) & 1;
      rezadd.bits[n_word] |= (((dig1 + dig2) + carr) & 1) << n_bit;
      carr = (dig1 + dig2 + carr) >> 1;
    }
  }
  for (int i = 0; i < 3; i++) {
    value->bits[i] = rezadd.bits[i];
  }

  return carr;
}

int s21_big_add(s21_decimal_big *value, s21_decimal_big num) {
  int dig1 = 0;
  int dig2 = 0;
  int carr = 0;
  s21_decimal_big rezadd = {{0, 0, 0, 0, 0, 0, 0}};

  if (value == NULL) {
    return 1;
  }

  for (int n_word = 0; n_word < 6; n_word++) {
    for (int n_bit = 0; n_bit < 32; n_bit++) {
      dig1 = (value->bits[n_word] >> n_bit) & 1;
      dig2 = (num.bits[n_word] >> n_bit) & 1;
      rezadd.bits[n_word] |= (((dig1 + dig2) + carr) & 1) << n_bit;
      carr = (dig1 + dig2 + carr) >> 1;
    }
  }
  for (int i = 0; i < 6; i++) {
    value->bits[i] = rezadd.bits[i];
  }

  return carr;
}

int s21_min_sub(s21_decimal *value, s21_decimal num) {
  int dig1 = 0;
  int dig2 = 0;
  int borr = 0;
  s21_decimal ostat = {{0, 0, 0, 0}};

  if (value == NULL) {
    return 1;
  }

  for (int n_word = 0; n_word < 3; n_word++) {
    for (int n_bit = 0; n_bit < 32; n_bit++) {
      dig1 = (value->bits[n_word] >> n_bit) & 1;
      dig2 = (num.bits[n_word] >> n_bit) & 1;
      if ((dig1 + borr) >= dig2) {
        ostat.bits[n_word] |= ((dig1 + borr) - dig2) << n_bit;
        borr = 0;
      } else {
        ostat.bits[n_word] |= ((dig1 + 2 + borr) - dig2) << n_bit;
        borr = -1;
      }
    }
  }
  for (int i = 0; i < 3; i++) {
    value->bits[i] = ostat.bits[i];
  }
  return 0;
}

int s21_big_sub(s21_decimal_big *value, s21_decimal_big num) {
  int dig1 = 0;
  int dig2 = 0;
  int borr = 0;
  s21_decimal_big ostat = {{0, 0, 0, 0, 0, 0, 0}};

  if (value == NULL) {
    return 1;
  }

  for (int n_word = 0; n_word < 6; n_word++) {
    for (int n_bit = 0; n_bit < 32; n_bit++) {
      dig1 = (value->bits[n_word] >> n_bit) & 1;
      dig2 = (num.bits[n_word] >> n_bit) & 1;
      if ((dig1 + borr) >= dig2) {
        ostat.bits[n_word] |= ((dig1 + borr) - dig2) << n_bit;
        borr = 0;
      } else {
        ostat.bits[n_word] |= ((dig1 + 2 + borr) - dig2) << n_bit;
        borr = -1;
      }
    }
  }
  for (int i = 0; i < 6; i++) {
    value->bits[i] = ostat.bits[i];
  }
  return 0;
}

int s21_zero_where(s21_decimal value) {
  int n_word = 0;
  int n_bit = 0;

  for (int word = 2; word >= 0; word--) {
    for (int bit = 28; bit >= 0; bit -= 4) {
      if ((value.bits[word] >> bit) != 0) {
        n_bit = bit;
        n_word = word;
        bit = -1;
        word = -1;
      }
    }
  }
  return n_word * 100 + n_bit;
}

int s21_big_is_zero(s21_decimal_big val) {
  int ret = 0;
  for (int i = 0; i < 6; i++) {
    ret += (val.bits[i] == 0) ? 0 : 1;
  }
  return (ret == 0) ? 1 : 0;
}

int s21_is_zero(s21_decimal val) {
  int ret = 0;
  for (int i = 0; i < 3; i++) {
    ret += (val.bits[i] == 0) ? 0 : 1;
  }
  return (ret == 0) ? 1 : 0;
}

void s21_make_zero(s21_decimal *value, int mod) {
  if (value == NULL) {
    return;
  }

  if (mod == 0) {
    for (int i = 0; i < 4; i++) {
      value->bits[i] = 0;
    }
  } else if (mod == 1) {
    for (int i = 0; i < 3; i++) {
      value->bits[i] = 0;
    }
  }
}

void s21_big_make_zero(s21_decimal_big *value, int mod) {
  if (value == NULL) {
    return;
  }

  if (mod == 0) {
    for (int i = 0; i < 6; i++) {
      value->bits[i] = 0;
    }
  } else if (mod == 1) {
    for (int i = 0; i < 5; i++) {
      value->bits[i] = 0;
    }
  }
}

void s21_10_div(s21_decimal *value, s21_decimal *ost) {
  uint64_t ostat = 0;

  if (value == NULL || ost == NULL) {
    return;
  }

  s21_make_zero(ost, 0);

  for (int i = 2; i >= 0; i--) {
    uint32_t part = (uint32_t)value->bits[i];
    uint64_t cur = (ostat << 32) | part;
    uint32_t q = (uint32_t)(cur / 10);
    ostat = cur % 10;
    value->bits[i] = (int)q;
  }
  ost->bits[0] = (int)ostat;
}

void s21_big_10_div(s21_decimal_big *value, s21_decimal_big *ost) {
  uint64_t ostat = 0;

  if (value == NULL || ost == NULL) {
    return;
  }

  s21_big_make_zero(ost, 0);

  for (int i = 5; i >= 0; i--) {
    uint32_t part = (uint32_t)value->bits[i];
    uint64_t cur = (ostat << 32) | part;
    uint32_t q = (uint32_t)(cur / 10);
    ostat = cur % 10;
    value->bits[i] = (int)q;
  }
  ost->bits[0] = (int)ostat;
}

int s21_copy(s21_decimal value, s21_decimal *result) {
  if (result == NULL) {
    return 1;
  }

  s21_make_zero(result, 0);
  for (int i = 0; i < 4; i++) {
    result->bits[i] = value.bits[i];
  }
  return 0;
}

int s21_big_copy(s21_decimal_big value, s21_decimal_big *result) {
  if (result == NULL) {
    return 1;
  }

  s21_big_make_zero(result, 0);
  for (int i = 0; i < 7; i++) {
    result->bits[i] = value.bits[i];
  }
  return 0;
}

int s21_get_cell_and_drob(s21_decimal *cell, s21_decimal *drob, int scale) {
  s21_decimal ten = {{10, 0, 0, 0}};
  s21_decimal power = {{0, 0, 0, 0}};
  s21_decimal sdrob = {{0, 0, 0, 0}};

  if (cell == NULL || drob == NULL) {
    return 1;
  }

  for (int i = 0; i < scale; i++) {
    s21_make_zero(drob, 0);
    s21_10_div(cell, &sdrob);
    for (int j = 0; j < i; j++) {
      s21_copy(sdrob, &power);
      s21_min_mul(power, ten, &sdrob);
    }
    s21_min_add(drob, sdrob);
  }
  return 0;
}

int s21_big_get_cell_and_drob(s21_decimal_big *cell, s21_decimal_big *drob,
                              int scale) {
  s21_decimal_big ten = {{10, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big power = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big sdrob = {{0, 0, 0, 0, 0, 0, 0}};

  if (cell == NULL || drob == NULL) {
    return 1;
  }

  s21_big_make_zero(drob, 0);
  for (int i = 0; i < scale; i++) {
    s21_big_make_zero(&sdrob, 0);
    s21_big_10_div(cell, &sdrob);
    for (int j = 0; j < i; j++) {
      s21_big_copy(sdrob, &power);
      s21_big_mul(power, ten, &sdrob);
    }
    s21_big_add(drob, sdrob);
  }
  return 0;
}

int s21_min_mul(s21_decimal val1, s21_decimal val2, s21_decimal *result) {
  s21_decimal val_mul = {{0, 0, 0, 0}};
  s21_decimal bits = {{0, 0, 0, 0}};
  uint64_t mul = 0;
  int f_over = 0;
  int n = 0;

  if (result == NULL) {
    return 1;
  }

  s21_make_zero(result, 0);
  for (int bit = 0; bit < 3; bit++) {
    int l = bit;
    for (int r = 0; r < bit + 1; r++) {
      uint64_t va1 = val1.bits[l] & 0xFFFFFFFF;
      uint64_t va2 = val2.bits[r] & 0xFFFFFFFF;
      mul = va2 * va1;
      s21_make_zero(&val_mul, 0);
      val_mul = s21_64_to_bits(mul);
      s21_min_add(&bits, val_mul);
      l--;
    }
    result->bits[n] = bits.bits[0];
    bits.bits[0] = bits.bits[1];
    bits.bits[1] = bits.bits[2];
    n++;
  }
  if (bits.bits[2] != 0 || bits.bits[1] != 0 || bits.bits[0] != 0) {
    f_over = 1;
  }
  return f_over;
}

int s21_big_mul(s21_decimal_big val1, s21_decimal_big val2,
                s21_decimal_big *result) {
  s21_decimal_big val_mul = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big bits = {{0, 0, 0, 0, 0, 0, 0}};
  uint64_t mul = 0;
  int f_over = 0;
  int n = 0;

  if (result == NULL) {
    return 1;
  }

  s21_big_make_zero(result, 0);
  for (int bit = 0; bit < 6; bit++) {
    int l = bit;
    for (int r = 0; r < bit + 1; r++) {
      uint64_t va1 = val1.bits[l] & 0xFFFFFFFF;
      uint64_t va2 = val2.bits[r] & 0xFFFFFFFF;
      mul = va2 * va1;
      s21_big_make_zero(&val_mul, 0);
      val_mul = s21_big_64_to_bits(mul);
      s21_big_add(&bits, val_mul);
      l--;
    }
    result->bits[n] = bits.bits[0];
    for (int b = 0; b < 5; b++) {
      bits.bits[b] = bits.bits[b + 1];
    }
    n++;
  }
  if (bits.bits[2] != 0 || bits.bits[1] != 0 || bits.bits[0] != 0) {
    f_over = 1;
  }
  return f_over;
}

int s21_is_pos_zero(s21_decimal val, int pos) {
  s21_decimal ost = {{0, 0, 0, 0}};
  int is_zero = 0;
  if (pos == 0) {
    s21_10_div(&val, &ost);
    is_zero = (ost.bits[0] == 0) ? 1 : 0;
  } else {
    s21_get_cell_and_drob(&val, &ost, pos - 1);
    s21_make_zero(&ost, 0);
    s21_10_div(&val, &ost);
    is_zero = (ost.bits[0] == 0) ? 1 : 0;
  }
  return is_zero;
}

int s21_big_what_is_pos(s21_decimal_big val, int pos) {
  s21_decimal_big ost = {{0, 0, 0, 0, 0, 0, 0}};
  int num = 0;
  if (pos == 0 || pos == 1) {
    s21_big_10_div(&val, &ost);
    num = ost.bits[0];
  } else {
    s21_big_get_cell_and_drob(&val, &ost, pos - 1);
    s21_big_make_zero(&ost, 0);
    s21_big_10_div(&val, &ost);
    num = ost.bits[0];
  }
  return num;
}

int s21_delete_zero(s21_decimal *drob, int *scale) {
  s21_decimal ost = {{0, 0, 0, 0}};
  s21_decimal buf = {{0, 0, 0, 0}};

  if (drob == NULL || scale == NULL) {
    return 1;
  }

  if (*scale) {
    if (s21_is_zero(*drob)) {
      s21_make_zero(drob, 0);
    } else {
      int is_zero = 1;
      is_zero = s21_is_pos_zero(*drob, 0);
      while (is_zero) {
        s21_make_zero(&buf, 0);
        s21_copy(*drob, &buf);
        if (s21_is_pos_zero(*drob, 0)) {
          s21_10_div(drob, &ost);
          *scale = *scale - 1;
          is_zero = (*scale == 0) ? 0 : 1;
        } else {
          is_zero = 0;
        }
      }
    }
  }
  return 0;
}

int s21_is_overfull(s21_decimal_big val) {
  int full = 0;
  for (int i = 3; i < 6; i++) {
    full += (val.bits[i] != 0) ? 1 : 0;
  }
  full = full ? 1 : 0;
  return full;
}

int s21_is_mantis_full(s21_decimal_big val) {
  int j = 0;
  for (int i = 0; i < 3; i++) {
    if ((unsigned int)val.bits[i] == 0xFFFFFFFF) {
      j++;
    }
  }
  return (j == 3) ? 1 : 0;
}

int s21_if_mantis_full(s21_decimal_big *value, int *scale) {
  int err = 0;

  if (value == NULL || scale == NULL) {
    return 1;
  }

  int full = s21_is_overfull(*value);
  if (full && (*scale)) {
    s21_decimal_big ost = {{0, 0, 0, 0, 0, 0, 0}};
    s21_decimal_big val = {{0, 0, 0, 0, 0, 0, 0}};
    int okr = 0;
    s21_big_copy(*value, &val);
    int f = 1;
    int ostscale = 0;
    while (f) {
      s21_big_10_div(&val, &ost);
      f = s21_is_overfull(val);
      ostscale++;
      if (ostscale > *scale) {
        f = 0;
        err = 1;
      }
    }
    if (!err) {
      if (ost.bits[0] > 5) {
        okr = 1;
      }
      if (ost.bits[0] == 5) {
        s21_big_copy(*value, &val);
        s21_big_get_cell_and_drob(&val, &ost, ostscale - 1);
        if (s21_big_is_zero(ost)) {
          int num = s21_big_what_is_pos(*value, ostscale + 1);
          okr = (num % 2 == 0) ? 0 : 1;
        } else {
          okr = 1;
        }
      }
      if (okr && s21_is_mantis_full(val)) {
        err = 1;
      }
    }
    if (!err) {
      s21_big_get_cell_and_drob(value, &ost, ostscale);
      s21_decimal_big okru = {{0, 0, 0, 0, 0, 0, 0}};
      okru.bits[0] = okr;
      s21_big_add(value, okru);
      if (s21_is_overfull(*value)) {
        err = 1;
      } else {
        *scale = *scale - ostscale;
      }
    }
  } else {
    err = full ? 1 : 0;
  }

  return err;
}

int s21_big_make_one_scale(s21_decimal_big *drob1, s21_decimal_big *drob2,
                           int *scale1, int scale2) {
  if (drob1 == NULL || drob2 == NULL || scale1 == NULL) {
    return 1;
  }

  if (*scale1 != scale2) {
    s21_decimal_big ten = {{10, 0, 0, 0, 0, 0, 0}};
    s21_decimal_big res = {{0, 0, 0, 0, 0, 0, 0}};
    if (*scale1 > scale2) {
      for (int i = 0; i < *scale1 - scale2; i++) {
        s21_big_mul(*drob2, ten, &res);
        s21_big_copy(res, drob2);
      }
    } else {
      for (int i = 0; i < scale2 - *scale1; i++) {
        s21_big_mul(*drob1, ten, &res);
        s21_big_copy(res, drob1);
      }
      *scale1 = scale2;
    }
  }
  return 0;
}

int s21_big_join_cell_and_drob(s21_decimal_big *cel, s21_decimal_big drob,
                               int *scale) {
  if (cel == NULL || scale == NULL) {
    return 1;
  }

  s21_decimal_big scaled = {{0, 0, 0, 0, 0, 0, 0}};
  int zero_scale = 0;

  s21_big_copy(*cel, &scaled);
  s21_big_make_one_scale(&scaled, &drob, &zero_scale, *scale);
  s21_big_copy(scaled, cel);
  s21_big_add(cel, drob);
  return s21_if_mantis_full(cel, scale);
}

s21_decimal s21_put_big_to_dec(s21_decimal_big bval) {
  s21_decimal val = {{0, 0, 0, 0}};
  for (int i = 0; i < 3; i++) {
    val.bits[i] = bval.bits[i];
  }
  val.bits[3] = bval.bits[6];
  return val;
}

int s21_abs_is_greater(s21_decimal val1, s21_decimal val2, int scale1,
                       int scale2) {
  s21_decimal_big bval1 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big bval2 = {{0, 0, 0, 0, 0, 0, 0}};
  int dig1 = 0;
  int dig2 = 0;

  s21_put_in_big(val1, &bval1);
  s21_put_in_big(val2, &bval2);
  if (scale1 != scale2) {
    s21_big_make_one_scale(&bval1, &bval2, &scale1, scale2);
  }
  for (int n_word = 5; n_word > -1; n_word--) {
    for (int i = 31; i > -1; i--) {
      dig1 = (bval1.bits[n_word] >> i) & 1;
      dig2 = (bval2.bits[n_word] >> i) & 1;
      if (dig1 + dig2 == 1) {
        n_word = -1;
        i = -1;
      }
    }
  }
  return dig1;
}

int s21_abs_is_equal(s21_decimal val1, s21_decimal val2, int scale1,
                     int scale2) {
  s21_decimal_big bval1 = {{0, 0, 0, 0, 0, 0, 0}};
  s21_decimal_big bval2 = {{0, 0, 0, 0, 0, 0, 0}};
  int dig1 = 0;
  int dig2 = 0;

  s21_put_in_big(val1, &bval1);
  s21_put_in_big(val2, &bval2);
  if (scale1 != scale2) {
    s21_big_make_one_scale(&bval1, &bval2, &scale1, scale2);
  }
  for (int n_word = 5; n_word > -1; n_word--) {
    for (int i = 31; i > -1; i--) {
      dig1 = (bval1.bits[n_word] >> i) & 1;
      dig2 = (bval2.bits[n_word] >> i) & 1;
      if (dig1 != dig2) {
        n_word = -1;
        i = -1;
        dig1 = 0;
      }
    }
    if (n_word == 0) {
      dig1 = 1;
    }
  }
  return dig1;
}

int s21_change_beetwen(s21_decimal *val1, s21_decimal *val2) {
  s21_decimal buf = {{0, 0, 0, 0}};

  if (val1 == NULL || val2 == NULL) {
    return 1;
  }

  s21_copy(*val1, &buf);
  s21_copy(*val2, val1);
  s21_copy(buf, val2);
  return 0;
}
