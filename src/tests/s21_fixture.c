#include "tests.h"

s21_matrix s21_fixture(int rows, int cols, const double *values) {
  s21_matrix a;
  ck_assert_int_eq(s21_create_matrix(rows, cols, &a), S21_OK);
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) a.matrix[i][j] = values[i * cols + j];
  }
  return a;
}
