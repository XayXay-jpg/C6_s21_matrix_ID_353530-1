#include "s21_internal.h"

int s21_calc_complements(s21_matrix *A, s21_matrix *result) {
  if (!s21_valid(A) || !result) return S21_INVALID;
  if (A->rows != A->columns) return S21_CALC_ERROR;

  int n = A->rows;
  s21_matrix out;
  int status = s21_create_matrix(n, n, &out);
  if (status != S21_OK) return status;

  if (n == 1) {
    out.matrix[0][0] = 1.0;
  } else {
    s21_matrix minor;
    status = s21_create_matrix(n - 1, n - 1, &minor);
    for (int i = 0; i < n && status == S21_OK; ++i) {
      for (int j = 0; j < n && status == S21_OK; ++j) {
        s21_fill_minor(A, i, j, &minor);
        status = s21_determinant(&minor, &out.matrix[i][j]);
        if ((i + j) % 2) out.matrix[i][j] *= -1.0;
      }
    }
    s21_remove_matrix(&minor);
  }
  if (status == S21_OK) {
    if (result == A) s21_remove_matrix(result);
    *result = out;
  } else {
    s21_remove_matrix(&out);
  }
  return status;
}
