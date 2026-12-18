#include "s21_internal.h"

int s21_inverse_matrix(s21_matrix *A, s21_matrix *result) {
  if (!s21_valid(A) || !result) return S21_INVALID;
  if (A->rows != A->columns) return S21_CALC_ERROR;

  s21_matrix out;
  int status = s21_create_matrix(A->rows, A->columns, &out);
  if (status == S21_OK) {
    for (int i = 0; i < A->rows; ++i) out.matrix[i][i] = 1.0;
    status = s21_reduce(A, NULL, &out);
    if (status == S21_OK) {
      if (result == A) s21_remove_matrix(result);
      *result = out;
    } else {
      s21_remove_matrix(&out);
    }
  }
  return status;
}
