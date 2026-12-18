#include "tests.h"

START_TEST(s21_test_scale) {
  s21_matrix a = s21_fixture(2, 2, (double[]){2, -1, 0, 3});
  s21_matrix out;
  ck_assert_int_eq(s21_mult_number(&a, -0.5, &out), S21_OK);
  s21_assert_matrix(&out, 2, 2, (double[]){-1, 0.5, 0, -1.5});
  ck_assert_int_eq(s21_mult_number(&a, 0, &a), S21_OK);
  s21_assert_matrix(&a, 2, 2, (double[4]){0});
  s21_remove_matrix(&out);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_invalid_scalar_args) {
  s21_matrix a = s21_fixture(1, 1, (double[]){1});
  ck_assert_int_eq(s21_mult_number(NULL, 3, &a), S21_INVALID);
  ck_assert_int_eq(s21_mult_number(&a, 3, NULL), S21_INVALID);
  s21_remove_matrix(&a);
}
END_TEST

void s21_register_mult_number(TCase *tc) {
  tcase_add_test(tc, s21_test_scale);
  tcase_add_test(tc, s21_test_invalid_scalar_args);
}
