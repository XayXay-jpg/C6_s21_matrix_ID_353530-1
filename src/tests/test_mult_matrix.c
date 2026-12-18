#include "tests.h"

START_TEST(s21_test_rectangular_product) {
  s21_matrix a = s21_fixture(2, 3, (double[]){1, 2, 3, 4, 5, 6});
  s21_matrix b = s21_fixture(3, 2, (double[]){7, 8, 9, 10, 11, 12});
  s21_matrix out;
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &out), S21_OK);
  s21_assert_matrix(&out, 2, 2, (double[]){58, 64, 139, 154});
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &b), S21_OK);
  ck_assert_int_eq(s21_eq_matrix(&out, &b), SUCCESS);
  s21_remove_matrix(&out);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(s21_test_mult_matrix_errors) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  s21_matrix b = s21_fixture(1, 1, (double[]){0});
  s21_matrix out;
  ck_assert_int_eq(s21_mult_matrix(&a, &b, &out), S21_CALC_ERROR);
  ck_assert_int_eq(s21_mult_matrix(NULL, &b, &out), S21_INVALID);
  ck_assert_int_eq(s21_mult_matrix(&a, NULL, &out), S21_INVALID);
  ck_assert_int_eq(s21_mult_matrix(&a, &b, NULL), S21_INVALID);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

void s21_register_mult_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_rectangular_product);
  tcase_add_test(tc, s21_test_mult_matrix_errors);
}
