#include "tests.h"

START_TEST(s21_test_sub_matrix_values) {
  s21_matrix a = s21_fixture(2, 2, (double[]){1, 2, -3, 0});
  s21_matrix b = s21_fixture(2, 2, (double[]){0.5, -1, 3, 7});
  s21_matrix out;
  ck_assert_int_eq(s21_sub_matrix(&a, &b, &out), S21_OK);
  s21_assert_matrix(&out, 2, 2, (double[]){0.5, 3, -6, -7});
  ck_assert_int_eq(s21_sub_matrix(&a, &b, &a), S21_OK);
  ck_assert_int_eq(s21_eq_matrix(&out, &a), SUCCESS);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
  s21_remove_matrix(&out);
}
END_TEST

START_TEST(s21_test_sub_matrix_errors) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  s21_matrix b = s21_fixture(1, 1, (double[]){0});
  s21_matrix out;
  ck_assert_int_eq(s21_sub_matrix(&a, &b, &out), S21_CALC_ERROR);
  ck_assert_int_eq(s21_sub_matrix(NULL, &b, &out), S21_INVALID);
  ck_assert_int_eq(s21_sub_matrix(&a, NULL, &out), S21_INVALID);
  ck_assert_int_eq(s21_sub_matrix(&a, &b, NULL), S21_INVALID);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

void s21_register_sub_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_sub_matrix_values);
  tcase_add_test(tc, s21_test_sub_matrix_errors);
}
