#include "s21_internal.h"

int s21_mult_number(s21_matrix *A, double number, s21_matrix *result) {
  if (!s21_valid(A) || !result) return S21_INVALID;

  s21_matrix out;
  int status = s21_create_matrix(A->rows, A->columns, &out);
  if (status == S21_OK) {
    for (int i = 0; i < A->rows; ++i) {
      for (int j = 0; j < A->columns; ++j)
        out.matrix[i][j] = A->matrix[i][j] * number;
    }
    if (result == A) s21_remove_matrix(result);
    *result = out;
  }
  return status;
}
