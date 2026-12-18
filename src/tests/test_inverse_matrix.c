#include "tests.h"

START_TEST(s21_test_inverse) {
  s21_matrix a = s21_fixture(3, 3, (double[]){2, 5, 7, 6, 3, 4, 5, -2, -3});
  s21_matrix out, product;
  ck_assert_int_eq(s21_inverse_matrix(&a, &out), S21_OK);
  s21_assert_matrix(&out, 3, 3,
                    (double[]){1, -1, 1, -38, 41, -34, 27, -29, 24});
  ck_assert_int_eq(s21_mult_matrix(&a, &out, &product), S21_OK);
  s21_assert_matrix(&product, 3, 3, (double[]){1, 0, 0, 0, 1, 0, 0, 0, 1});
  s21_remove_matrix(&product);
  s21_remove_matrix(&out);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_small_pivot) {
  s21_matrix a = s21_fixture(1, 1, (double[]){1e-9});
  ck_assert_int_eq(s21_inverse_matrix(&a, &a), S21_OK);
  ck_assert_double_eq_tol(a.matrix[0][0], 1e9, 1e-6);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_singular_inverse) {
  s21_matrix a = s21_fixture(3, 3, (double[]){1, 2, 3, 4, 5, 6, 7, 8, 9});
  s21_matrix out = {0};
  ck_assert_int_eq(s21_inverse_matrix(&a, &out), S21_CALC_ERROR);
  ck_assert_ptr_null(out.matrix);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_dependent_rows) {
  // The last row is the sum of the first two.
  const double values[] = {
      9,  -8, -5, -5, 8,  -9, -1, -3, 2, 9, -4, -8, 6, 6,   7,  -9, 3, 7,
      -9, 7,  -6, 5,  -2, -4, 9,  -5, 8, 5, 0,  8,  8, -11, -3, 4,  4, -17,
  };
  s21_matrix a = s21_fixture(6, 6, values), out;
  double det;
  ck_assert_int_eq(s21_determinant(&a, &det), S21_OK);
  ck_assert_double_eq(det, 0);
  ck_assert_int_eq(s21_inverse_matrix(&a, &out), S21_CALC_ERROR);
  s21_remove_matrix(&a);
}
END_TEST

START_TEST(s21_test_inverse_matrix_errors) {
  s21_matrix a = s21_fixture(1, 2, (double[]){1, 2});
  s21_matrix out;
  ck_assert_int_eq(s21_inverse_matrix(&a, &out), S21_CALC_ERROR);
  ck_assert_int_eq(s21_inverse_matrix(&a, NULL), S21_INVALID);
  ck_assert_int_eq(s21_inverse_matrix(NULL, &out), S21_INVALID);
  s21_remove_matrix(&a);
}
END_TEST

void s21_register_inverse_matrix(TCase *tc) {
  tcase_add_test(tc, s21_test_inverse);
  tcase_add_test(tc, s21_test_small_pivot);
  tcase_add_test(tc, s21_test_singular_inverse);
  tcase_add_test(tc, s21_test_dependent_rows);
  tcase_add_test(tc, s21_test_inverse_matrix_errors);
}
