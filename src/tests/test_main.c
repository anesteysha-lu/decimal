#include "legacy/test.h"
#include "test.h"

Suite* s21_other_suite(void);

int main(void) {
  SRunner* runner = srunner_create(add_suite0());

  srunner_add_suite(runner, add_suite1());
  srunner_add_suite(runner, add_suite2());
  srunner_add_suite(runner, add_suite3());
  srunner_add_suite(runner, add_suite4());
  srunner_add_suite(runner, add_suite5());
  srunner_add_suite(runner, add_suite6());
  srunner_add_suite(runner, add_suite7());
  srunner_add_suite(runner, add_suite8());
  srunner_add_suite(runner, add_suite9());

  srunner_add_suite(runner, sub_suite0());
  srunner_add_suite(runner, sub_suite1());
  srunner_add_suite(runner, sub_suite2());
  srunner_add_suite(runner, sub_suite3());
  srunner_add_suite(runner, sub_suite4());
  srunner_add_suite(runner, sub_suite5());
  srunner_add_suite(runner, sub_suite6());
  srunner_add_suite(runner, sub_suite7());
  srunner_add_suite(runner, sub_suite8());
  srunner_add_suite(runner, sub_suite9());

  srunner_add_suite(runner, mul_suite0());
  srunner_add_suite(runner, mul_suite1());
  srunner_add_suite(runner, mul_suite2());
  srunner_add_suite(runner, mul_suite3());
  srunner_add_suite(runner, mul_suite4());
  srunner_add_suite(runner, mul_suite5());
  srunner_add_suite(runner, mul_suite6());
  srunner_add_suite(runner, mul_suite7());
  srunner_add_suite(runner, mul_suite8());
  srunner_add_suite(runner, mul_suite9());
  srunner_add_suite(runner, suite_div());
  srunner_add_suite(runner, s21_convertors_suite());
  srunner_add_suite(runner, s21_convertors_fitd_suite());
  srunner_add_suite(runner, s21_convertors_fdti_suite());
  srunner_add_suite(runner, s21_convertors_fftd_suite());
  srunner_add_suite(runner, s21_convertors_fdtf_suite());

  srunner_add_suite(runner, is_less_suite1());
  srunner_add_suite(runner, is_less_suite2());
  srunner_add_suite(runner, is_less_suite3());
  srunner_add_suite(runner, is_less_suite4());
  srunner_add_suite(runner, is_less_suite5());
  srunner_add_suite(runner, is_less_suite6());
  srunner_add_suite(runner, is_less_suite7());
  srunner_add_suite(runner, is_less_suite8());
  srunner_add_suite(runner, is_less_suite9());
  srunner_add_suite(runner, is_less_suite10());
  srunner_add_suite(runner, is_less_suite11());
  srunner_add_suite(runner, is_less_suite12());
  srunner_add_suite(runner, is_less_suite13());
  srunner_add_suite(runner, is_less_suite14());
  srunner_add_suite(runner, is_less_suite15());
  srunner_add_suite(runner, is_less_suite16());

  srunner_add_suite(runner, is_equal_suite1());
  srunner_add_suite(runner, is_equal_suite2());
  srunner_add_suite(runner, is_equal_suite3());
  srunner_add_suite(runner, is_equal_suite4());
  srunner_add_suite(runner, is_equal_suite5());
  srunner_add_suite(runner, is_equal_suite6());
  srunner_add_suite(runner, is_equal_suite7());
  srunner_add_suite(runner, is_equal_suite8());
  srunner_add_suite(runner, is_equal_suite9());
  srunner_add_suite(runner, is_equal_suite10());
  srunner_add_suite(runner, is_equal_suite11());
  srunner_add_suite(runner, is_equal_suite12());
  srunner_add_suite(runner, is_equal_suite13());
  srunner_add_suite(runner, is_equal_suite14());
  srunner_add_suite(runner, is_equal_suite15());
  srunner_add_suite(runner, is_equal_suite16());

  srunner_add_suite(runner, is_less_or_equal_suite1());
  srunner_add_suite(runner, is_less_or_equal_suite2());
  srunner_add_suite(runner, is_less_or_equal_suite3());
  srunner_add_suite(runner, is_less_or_equal_suite4());
  srunner_add_suite(runner, is_less_or_equal_suite5());
  srunner_add_suite(runner, is_less_or_equal_suite6());
  srunner_add_suite(runner, is_less_or_equal_suite7());
  srunner_add_suite(runner, is_less_or_equal_suite8());
  srunner_add_suite(runner, is_less_or_equal_suite9());
  srunner_add_suite(runner, is_less_or_equal_suite10());
  srunner_add_suite(runner, is_less_or_equal_suite11());
  srunner_add_suite(runner, is_less_or_equal_suite12());
  srunner_add_suite(runner, is_less_or_equal_suite13());
  srunner_add_suite(runner, is_less_or_equal_suite14());
  srunner_add_suite(runner, is_less_or_equal_suite15());
  srunner_add_suite(runner, is_less_or_equal_suite16());

  srunner_add_suite(runner, is_greater_suite1());
  srunner_add_suite(runner, is_greater_suite2());
  srunner_add_suite(runner, is_greater_suite3());
  srunner_add_suite(runner, is_greater_suite4());
  srunner_add_suite(runner, is_greater_suite5());
  srunner_add_suite(runner, is_greater_suite6());
  srunner_add_suite(runner, is_greater_suite7());
  srunner_add_suite(runner, is_greater_suite8());
  srunner_add_suite(runner, is_greater_suite9());
  srunner_add_suite(runner, is_greater_suite10());
  srunner_add_suite(runner, is_greater_suite11());
  srunner_add_suite(runner, is_greater_suite12());
  srunner_add_suite(runner, is_greater_suite13());
  srunner_add_suite(runner, is_greater_suite14());
  srunner_add_suite(runner, is_greater_suite15());
  srunner_add_suite(runner, is_greater_suite16());

  srunner_add_suite(runner, is_greater_or_equal_suite1());
  srunner_add_suite(runner, is_greater_or_equal_suite2());
  srunner_add_suite(runner, is_greater_or_equal_suite3());
  srunner_add_suite(runner, is_greater_or_equal_suite4());
  srunner_add_suite(runner, is_greater_or_equal_suite5());
  srunner_add_suite(runner, is_greater_or_equal_suite6());
  srunner_add_suite(runner, is_greater_or_equal_suite7());
  srunner_add_suite(runner, is_greater_or_equal_suite8());
  srunner_add_suite(runner, is_greater_or_equal_suite9());
  srunner_add_suite(runner, is_greater_or_equal_suite10());
  srunner_add_suite(runner, is_greater_or_equal_suite11());
  srunner_add_suite(runner, is_greater_or_equal_suite12());
  srunner_add_suite(runner, is_greater_or_equal_suite13());
  srunner_add_suite(runner, is_greater_or_equal_suite14());
  srunner_add_suite(runner, is_greater_or_equal_suite15());
  srunner_add_suite(runner, is_greater_or_equal_suite16());

  srunner_add_suite(runner, is_not_equal_suite1());
  srunner_add_suite(runner, is_not_equal_suite2());
  srunner_add_suite(runner, is_not_equal_suite3());
  srunner_add_suite(runner, is_not_equal_suite4());
  srunner_add_suite(runner, is_not_equal_suite5());
  srunner_add_suite(runner, is_not_equal_suite6());
  srunner_add_suite(runner, is_not_equal_suite7());
  srunner_add_suite(runner, is_not_equal_suite8());
  srunner_add_suite(runner, is_not_equal_suite9());
  srunner_add_suite(runner, is_not_equal_suite10());
  srunner_add_suite(runner, is_not_equal_suite11());
  srunner_add_suite(runner, is_not_equal_suite12());
  srunner_add_suite(runner, is_not_equal_suite13());
  srunner_add_suite(runner, is_not_equal_suite14());
  srunner_add_suite(runner, is_not_equal_suite15());
  srunner_add_suite(runner, is_not_equal_suite16());

  srunner_add_suite(runner, s21_negate_suite());
  srunner_add_suite(runner, s21_other_suite());

  srunner_set_fork_status(runner, CK_NOFORK);
  srunner_run_all(runner, CK_NORMAL);

  int failed_count = srunner_ntests_failed(runner);

  srunner_free(runner);
  return failed_count == 0 ? 0 : 1;
}
