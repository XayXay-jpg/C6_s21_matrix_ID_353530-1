#include "tests.h"

START_TEST(s21_test_precision) {
  s21_matrix a = s21_fixture(1, 2, (double[]){-1.5, 0});
  s21_matrix b = s21_fixture(1, 2, (double[]){-1.5, 0});
  ck_assert_int_eq(s21_eq_matrix(&a, &b), SUCCESS);
  b.matrix[0][1] = -0.0000009;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), SUCCESS);
  b.matrix[0][1] = 0.000001;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  b.matrix[0][1] = NAN;
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

START_TEST(s21_test_different_shapes) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  s21_matrix b = s21_fixture(2, 1, (double[]){1, 2});
  ck_assert_int_eq(s21_eq_matrix(&a, &b), FAILURE);
  ck_assert_int_eq(s21_eq_matrix(NULL, &b), FAILURE);
  s21_remove_matrix(&a);
  s21_remove_matrix(&b);
}
END_TEST

void s21_register_eq_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_precision);
  tcase_add_test(tc, s21_test_different_shapes);
}
