#include "s21_internal.h"

void s21_remove_matrix(s21_matrix *A) {
  if (A) {
    if (A->matrix) {
      for (int i = 0; i < A->rows; ++i) free(A->matrix[i]);
      free(A->matrix);
    }
    *A = (s21_matrix){0};
  }
}
