#include "test.h"

int main() {
  SRunner *sr;

  sr = srunner_create(NULL);
  srunner_add_suite(sr, add_suite0());
  srunner_add_suite(sr, add_suite1());
  srunner_add_suite(sr, add_suite2());
  srunner_add_suite(sr, add_suite3());
  srunner_add_suite(sr, add_suite4());
  srunner_add_suite(sr, add_suite5());
  srunner_add_suite(sr, add_suite6());
  srunner_add_suite(sr, add_suite7());
  srunner_add_suite(sr, add_suite8());
  srunner_add_suite(sr, add_suite9());

  srunner_add_suite(sr, sub_suite0());
  srunner_add_suite(sr, sub_suite1());
  srunner_add_suite(sr, sub_suite2());
  srunner_add_suite(sr, sub_suite3());
  srunner_add_suite(sr, sub_suite4());
  srunner_add_suite(sr, sub_suite5());
  srunner_add_suite(sr, sub_suite6());
  srunner_add_suite(sr, sub_suite7());
  srunner_add_suite(sr, sub_suite8());
  srunner_add_suite(sr, sub_suite9());

  srunner_add_suite(sr, mul_suite0());
  srunner_add_suite(sr, mul_suite1());
  srunner_add_suite(sr, mul_suite2());
  srunner_add_suite(sr, mul_suite3());
  srunner_add_suite(sr, mul_suite4());
  srunner_add_suite(sr, mul_suite5());
  srunner_add_suite(sr, mul_suite6());
  srunner_add_suite(sr, mul_suite7());
  srunner_add_suite(sr, mul_suite8());
  srunner_add_suite(sr, mul_suite9());

  srunner_add_suite(sr, suite_div());

  srunner_add_suite(sr, is_less_suite1());
  srunner_add_suite(sr, is_less_suite2());
  srunner_add_suite(sr, is_less_suite3());
  srunner_add_suite(sr, is_less_suite4());
  srunner_add_suite(sr, is_less_suite5());
  srunner_add_suite(sr, is_less_suite6());
  srunner_add_suite(sr, is_less_suite7());
  srunner_add_suite(sr, is_less_suite8());
  srunner_add_suite(sr, is_less_suite9());
  srunner_add_suite(sr, is_less_suite10());
  srunner_add_suite(sr, is_less_suite11());
  srunner_add_suite(sr, is_less_suite12());
  srunner_add_suite(sr, is_less_suite13());
  srunner_add_suite(sr, is_less_suite14());
  srunner_add_suite(sr, is_less_suite15());
  srunner_add_suite(sr, is_less_suite16());

  srunner_add_suite(sr, is_equal_suite1());
  srunner_add_suite(sr, is_equal_suite2());
  srunner_add_suite(sr, is_equal_suite3());
  srunner_add_suite(sr, is_equal_suite4());
  srunner_add_suite(sr, is_equal_suite5());
  srunner_add_suite(sr, is_equal_suite6());
  srunner_add_suite(sr, is_equal_suite7());
  srunner_add_suite(sr, is_equal_suite8());
  srunner_add_suite(sr, is_equal_suite9());
  srunner_add_suite(sr, is_equal_suite10());
  srunner_add_suite(sr, is_equal_suite11());
  srunner_add_suite(sr, is_equal_suite12());
  srunner_add_suite(sr, is_equal_suite13());
  srunner_add_suite(sr, is_equal_suite14());
  srunner_add_suite(sr, is_equal_suite15());
  srunner_add_suite(sr, is_equal_suite16());

  srunner_add_suite(sr, is_less_or_equal_suite1());
  srunner_add_suite(sr, is_less_or_equal_suite2());
  srunner_add_suite(sr, is_less_or_equal_suite3());
  srunner_add_suite(sr, is_less_or_equal_suite4());
  srunner_add_suite(sr, is_less_or_equal_suite5());
  srunner_add_suite(sr, is_less_or_equal_suite6());
  srunner_add_suite(sr, is_less_or_equal_suite7());
  srunner_add_suite(sr, is_less_or_equal_suite8());
  srunner_add_suite(sr, is_less_or_equal_suite9());
  srunner_add_suite(sr, is_less_or_equal_suite10());
  srunner_add_suite(sr, is_less_or_equal_suite11());
  srunner_add_suite(sr, is_less_or_equal_suite12());
  srunner_add_suite(sr, is_less_or_equal_suite13());
  srunner_add_suite(sr, is_less_or_equal_suite14());
  srunner_add_suite(sr, is_less_or_equal_suite15());
  srunner_add_suite(sr, is_less_or_equal_suite16());

  srunner_add_suite(sr, is_greater_suite1());
  srunner_add_suite(sr, is_greater_suite2());
  srunner_add_suite(sr, is_greater_suite3());
  srunner_add_suite(sr, is_greater_suite4());
  srunner_add_suite(sr, is_greater_suite5());
  srunner_add_suite(sr, is_greater_suite6());
  srunner_add_suite(sr, is_greater_suite7());
  srunner_add_suite(sr, is_greater_suite8());
  srunner_add_suite(sr, is_greater_suite9());
  srunner_add_suite(sr, is_greater_suite10());
  srunner_add_suite(sr, is_greater_suite11());
  srunner_add_suite(sr, is_greater_suite12());
  srunner_add_suite(sr, is_greater_suite13());
  srunner_add_suite(sr, is_greater_suite14());
  srunner_add_suite(sr, is_greater_suite15());
  srunner_add_suite(sr, is_greater_suite16());

  srunner_add_suite(sr, is_greater_or_equal_suite1());
  srunner_add_suite(sr, is_greater_or_equal_suite2());
  srunner_add_suite(sr, is_greater_or_equal_suite3());
  srunner_add_suite(sr, is_greater_or_equal_suite4());
  srunner_add_suite(sr, is_greater_or_equal_suite5());
  srunner_add_suite(sr, is_greater_or_equal_suite6());
  srunner_add_suite(sr, is_greater_or_equal_suite7());
  srunner_add_suite(sr, is_greater_or_equal_suite8());
  srunner_add_suite(sr, is_greater_or_equal_suite9());
  srunner_add_suite(sr, is_greater_or_equal_suite10());
  srunner_add_suite(sr, is_greater_or_equal_suite11());
  srunner_add_suite(sr, is_greater_or_equal_suite12());
  srunner_add_suite(sr, is_greater_or_equal_suite13());
  srunner_add_suite(sr, is_greater_or_equal_suite14());
  srunner_add_suite(sr, is_greater_or_equal_suite15());
  srunner_add_suite(sr, is_greater_or_equal_suite16());

  srunner_add_suite(sr, is_not_equal_suite1());
  srunner_add_suite(sr, is_not_equal_suite2());
  srunner_add_suite(sr, is_not_equal_suite3());
  srunner_add_suite(sr, is_not_equal_suite4());
  srunner_add_suite(sr, is_not_equal_suite5());
  srunner_add_suite(sr, is_not_equal_suite6());
  srunner_add_suite(sr, is_not_equal_suite7());
  srunner_add_suite(sr, is_not_equal_suite8());
  srunner_add_suite(sr, is_not_equal_suite9());
  srunner_add_suite(sr, is_not_equal_suite10());
  srunner_add_suite(sr, is_not_equal_suite11());
  srunner_add_suite(sr, is_not_equal_suite12());
  srunner_add_suite(sr, is_not_equal_suite13());
  srunner_add_suite(sr, is_not_equal_suite14());
  srunner_add_suite(sr, is_not_equal_suite15());
  srunner_add_suite(sr, is_not_equal_suite16());

  srunner_add_suite(sr, s21_accessors_suite());
  srunner_add_suite(sr, s21_misc_suite());
  srunner_add_suite(sr, s21_convertors_fitd_suite());
  srunner_add_suite(sr, s21_convertors_fdti_suite());
  srunner_add_suite(sr, s21_convertors_fftd_suite());
  srunner_add_suite(sr, s21_convertors_fdtf_suite());

  // other
  srunner_add_suite(sr, s21_negate_suite());
  srunner_add_suite(sr, s21_other_suite());

  srunner_set_fork_status(sr, CK_NOFORK);
  // srunner_set_log(sr, "-");
  srunner_run_all(
      sr, CK_NORMAL);  // CK_SILENT || CK_MINIMAL || CK_NORMAL || CK_VERBOSE

  int all = srunner_ntests_run(sr);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  int successed = all - failed;

  printf(
      "========= ALL: %d ========= SUCCESSED: %d ========= FAILED: %d "
      "=========\n",
      all, successed, failed);
  return failed == 0 ? 0 : 1;
}
