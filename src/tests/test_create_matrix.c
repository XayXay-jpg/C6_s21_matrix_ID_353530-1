#include "tests.h"

START_TEST(s21_test_zero_initialized) {
  s21_matrix a;
  ck_assert_int_eq(s21_create_matrix(2, 3, &a), S21_OK);
  s21_assert_matrix(&a, 2, 3, (double[6]){0});
  a.matrix[1][0] = 9;
  ck_assert_double_eq(a.matrix[0][0], 0);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_invalid_size) {
  s21_matrix a;
  ck_assert_int_eq(s21_create_matrix(0, 3, &a), S21_INVALID);
  ck_assert_int_eq(s21_create_matrix(1, -1, &a), S21_INVALID);
  ck_assert_int_eq(s21_create_matrix(INT_MAX, INT_MAX, &a), S21_INVALID);
  ck_assert_ptr_null(a.matrix);
  ck_assert_int_eq(s21_create_matrix(1, 1, NULL), S21_INVALID);
}
END_TEST

void s21_register_create_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_zero_initialized);
  tcase_add_test(tc, s21_test_invalid_size);
}
