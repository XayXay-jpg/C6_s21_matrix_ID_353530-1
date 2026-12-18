#include "s21_internal.h"

int s21_eq_matrix(s21_matrix *A, s21_matrix *B) {
  int equal = s21_valid(A) && s21_valid(B) && A->rows == B->rows &&
              A->columns == B->columns;
  for (int i = 0; equal && i < A->rows; ++i) {
    for (int j = 0; equal && j < A->columns; ++j) {
      equal = fabs(A->matrix[i][j] - B->matrix[i][j]) < 1e-6;
    }
  }
  return equal ? SUCCESS : FAILURE;
}
