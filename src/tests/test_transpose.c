#include "tests.h"

START_TEST(s21_test_rectangular_transpose) {
  s21_matrix a = s21_fixture(2, 3, (double[]){1, 2, 3, 4, 5, 6});
  s21_matrix out;
  ck_assert_int_eq(s21_transpose(&a, &out), S21_OK);
  s21_assert_matrix(&out, 3, 2, (double[]){1, 4, 2, 5, 3, 6});
  ck_assert_int_eq(s21_transpose(&out, &out), S21_OK);
  ck_assert_int_eq(s21_eq_matrix(&out, &a), SUCCESS);
  s21_remove_matrix(&out);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_invalid_row) {
  double row[] = {1, 2};
  double *rows[] = {row, NULL};
  s21_matrix broken = {rows, 2, 2}, out;
  ck_assert_int_eq(s21_transpose(&broken, &out), S21_INVALID);
  ck_assert_int_eq(s21_transpose(NULL, &out), S21_INVALID);
  s21_matrix a = s21_fixture(1, 1, row);
  ck_assert_int_eq(s21_transpose(&a, NULL), S21_INVALID);
  s21_remove_matrix(&a);
}
END_TEST

void s21_register_transpose(TCase *tc) {
  tcase_add_test(tc, s21_test_rectangular_transpose);
  tcase_add_test(tc, s21_test_invalid_row);
}
