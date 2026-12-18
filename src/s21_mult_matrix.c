#include "s21_internal.h"

int s21_mult_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  if (!s21_valid(A) || !s21_valid(B) || !result) return S21_INVALID;
  if (A->columns != B->rows) return S21_CALC_ERROR;

  s21_matrix out;
  int status = s21_create_matrix(A->rows, B->columns, &out);
  if (status == S21_OK) {
    for (int i = 0; i < A->rows; ++i) {
      for (int k = 0; k < A->columns; ++k) {
        for (int j = 0; j < B->columns; ++j)
          out.matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
    if (result == A || result == B) s21_remove_matrix(result);
    *result = out;
  }
  return status;
}
