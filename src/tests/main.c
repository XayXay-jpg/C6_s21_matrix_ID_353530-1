#include "tests.h"

int main(void) {
  Suite *suite = suite_create("s21_matrix");
  TCase *tc = tcase_create("Matrix operations");
  s21_register_create_matrix(tc);
  s21_register_remove_matrix(tc);
  s21_register_eq_matrix(tc);
  s21_register_mult_number(tc);
  s21_register_mult_matrix(tc);
  s21_register_transpose(tc);
  s21_register_determinant(tc);
  s21_register_calc_complements(tc);
  s21_register_inverse_matrix(tc);
  s21_register_sum_matrix(tc);
  s21_register_sub_matrix(tc);
  suite_add_tcase(suite, tc);
  SRunner *runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return failed != 0;
}
