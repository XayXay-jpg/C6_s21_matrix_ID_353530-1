#include "s21_internal.h"

int s21_add_scaled(s21_matrix *a, s21_matrix *b, int sign, s21_matrix *result) {
  if (!s21_valid(a) || !s21_valid(b) || !result) return S21_INVALID;
  if (a->rows != b->rows || a->columns != b->columns) return S21_CALC_ERROR;

  s21_matrix out;
  int status = s21_create_matrix(a->rows, a->columns, &out);
  if (status == S21_OK) {
    for (int i = 0; i < a->rows; ++i) {
      for (int j = 0; j < a->columns; ++j)
        out.matrix[i][j] = a->matrix[i][j] + sign * b->matrix[i][j];
    }
    if (result == a || result == b) s21_remove_matrix(result);
    *result = out;
  }
  return status;
}
