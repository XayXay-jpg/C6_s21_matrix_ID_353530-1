#include "s21_internal.h"

int s21_determinant(s21_matrix *A, double *result) {
  if (!s21_valid(A) || !result) return S21_INVALID;
  if (A->rows != A->columns) return S21_CALC_ERROR;

  return s21_reduce(A, result, NULL);
}
