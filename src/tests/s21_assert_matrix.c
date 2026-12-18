#include "tests.h"

void s21_assert_matrix(const s21_matrix *a, int rows, int cols,
                       const double *values) {
  ck_assert_int_eq(a->rows, rows);
  ck_assert_int_eq(a->columns, cols);
  ck_assert_ptr_nonnull(a->matrix);
  for (int i = 0; i < rows; ++i) {
    ck_assert_ptr_nonnull(a->matrix[i]);
    for (int j = 0; j < cols; ++j)
      ck_assert_double_eq_tol(a->matrix[i][j], values[i * cols + j], 1e-6);
  }
}
