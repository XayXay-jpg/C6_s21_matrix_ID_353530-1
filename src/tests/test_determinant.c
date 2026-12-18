#include "tests.h"

START_TEST(s21_test_row_swap) {
  s21_matrix a = s21_fixture(2, 2, (double[]){0, 3, 2, 4});
  double det;
  ck_assert_int_eq(s21_determinant(&a, &det), S21_OK);
  ck_assert_double_eq_tol(det, -6, 1e-6);
  s21_assert_matrix(&a, 2, 2, (double[]){0, 3, 2, 4});
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_singular_det) {
  s21_matrix a = s21_fixture(3, 3, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});
  double det;
  ck_assert_int_eq(s21_determinant(&a, &det), S21_OK);
  ck_assert_double_eq(det, 0);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_small_det) {
  s21_matrix a = s21_fixture(1, 1, (double[]){-1e-9});
  double det;
  ck_assert_int_eq(s21_determinant(&a, &det), S21_OK);
  ck_assert_double_eq(det, -1e-9);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_determinant_errors) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  double out;
  ck_assert_int_eq(s21_determinant(&a, &out), S21_CALC_ERROR);
  ck_assert_int_eq(s21_determinant(&a, NULL), S21_INVALID);
  ck_assert_int_eq(s21_determinant(NULL, &out), S21_INVALID);
  s21_remove_matrix(&a);
}
END_TEST

void s21_register_determinant(TCase *tc) {
  tcase_add_test(tc, s21_test_row_swap);
  tcase_add_test(tc, s21_test_singular_det);
  tcase_add_test(tc, s21_test_small_det);
  tcase_add_test(tc, s21_test_determinant_errors);
}
