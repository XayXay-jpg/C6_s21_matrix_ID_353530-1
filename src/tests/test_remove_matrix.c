#include "tests.h"

START_TEST(s21_test_release) {
  s21_matrix a = s21_fixture(3, 1, (double[]){1, 2, 3});
  s21_remove_matrix(&a);
  ck_assert_ptr_null(a.matrix);
  ck_assert_int_eq(a.rows, 0);
  ck_assert_int_eq(a.columns, 0);
  s21_remove_matrix(&a);
  s21_remove_matrix(NULL);
}
END_TEST

void s21_register_remove_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_release);
}
