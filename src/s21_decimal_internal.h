#ifndef S21_DECIMAL_INTERNAL_H
#define S21_DECIMAL_INTERNAL_H

#include <stddef.h>
#include <stdint.h>

#include "s21_decimal.h"

typedef struct {
  int bits[7];
} s21_decimal_big;

int s21_copy(s21_decimal value, s21_decimal *result);
int s21_big_copy(s21_decimal_big value, s21_decimal_big *result);

int s21_get_sign_scale(s21_decimal value, int *sign, int *scale);
int s21_put_sign_scale(s21_decimal *val, int sign, int scale);
int s21_get_cell_and_drob(s21_decimal *cell, s21_decimal *drob, int scale);
int s21_big_get_cell_and_drob(s21_decimal_big *cell, s21_decimal_big *drob,
                              int scale);
int s21_is_overfull(s21_decimal_big val);
int s21_is_mantis_full(s21_decimal_big val);
int s21_if_mantis_full(s21_decimal_big *value, int *scale);
int s21_big_make_one_scale(s21_decimal_big *drob1, s21_decimal_big *drob2,
                           int *scale1, int scale2);
int s21_big_join_cell_and_drob(s21_decimal_big *cel, s21_decimal_big drob,
                               int *scale);

int s21_put_in_big(s21_decimal value, s21_decimal_big *bigv);
int s21_make_64_to_32(uint64_t bigv, int *val);

int s21_min_add(s21_decimal *value, s21_decimal num);
int s21_big_add(s21_decimal_big *value, s21_decimal_big num);
int s21_min_sub(s21_decimal *value, s21_decimal num);
int s21_big_sub(s21_decimal_big *value, s21_decimal_big num);
int s21_min_mul(s21_decimal val1, s21_decimal val2, s21_decimal *result);
int s21_big_mul(s21_decimal_big val1, s21_decimal_big val2,
                s21_decimal_big *result);
void s21_10_div(s21_decimal *value, s21_decimal *ost);
void s21_big_10_div(s21_decimal_big *value, s21_decimal_big *ost);

int s21_zero_where(s21_decimal value);
int s21_is_pos_zero(s21_decimal val, int pos);
int s21_big_what_is_pos(s21_decimal_big val, int pos);
int s21_big_is_zero(s21_decimal_big val);
int s21_is_zero(s21_decimal val);
void s21_make_zero(s21_decimal *value, int mod);
void s21_big_make_zero(s21_decimal_big *value, int mod);
int s21_delete_zero(s21_decimal *drob, int *scale);
int s21_abs_is_greater(s21_decimal val1, s21_decimal val2, int scale1,
                       int scale2);
int s21_change_beetwen(s21_decimal *val1, s21_decimal *val2);
int s21_abs_is_equal(s21_decimal val1, s21_decimal val2, int scale1,
                     int scale2);

s21_decimal s21_64_to_bits(uint64_t val);
s21_decimal_big s21_big_64_to_bits(uint64_t val);
s21_decimal s21_put_big_to_dec(s21_decimal_big bval);

#endif
