#include "tests.h"

START_TEST(s21_test_cofactors) {
  s21_matrix a = s21_fixture(3, 3, (double[]){2, 5, 7, 6, 3, 4, 5, -2, -3});
  s21_matrix out;
  ck_assert_int_eq(s21_calc_complements(&a, &out), S21_OK);
  s21_assert_matrix(&out, 3, 3,
                    (double[]){-1, 38, -27, 1, -41, 29, -1, 34, -24});
  s21_remove_matrix(&a);
  s21_remove_matrix(&out);
}
END_TEST

START_TEST(s21_test_empty_minor) {
  s21_matrix a = s21_fixture(1, 1, (double[]){0});
  ck_assert_int_eq(s21_calc_complements(&a, &a), S21_OK);
  ck_assert_double_eq(a.matrix[0][0], 1);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_singular_cofactors) {
  s21_matrix a = s21_fixture(2, 2, (double[]){1, 2, 2, 4});
  ck_assert_int_eq(s21_calc_complements(&a, &a), S21_OK);
  s21_assert_matrix(&a, 2, 2, (double[]){4, -2, -2, 1});
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_calc_complements_errors) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  s21_matrix out;
  ck_assert_int_eq(s21_calc_complements(&a, &out), S21_CALC_ERROR);
  ck_assert_int_eq(s21_calc_complements(&a, NULL), S21_INVALID);
  ck_assert_int_eq(s21_calc_complements(NULL, &out), S21_INVALID);
  s21_remove_matrix(&a);
}
END_TEST

void s21_register_calc_complements(TCase *tc) {
  tcase_add_test(tc, s21_test_cofactors);
  tcase_add_test(tc, s21_test_empty_minor);
  tcase_add_test(tc, s21_test_singular_cofactors);
  tcase_add_test(tc, s21_test_calc_complements_errors);
}
