#include "s21_internal.h"

void s21_swap_rows(s21_matrix *a, int i, int j) {
  double *row = a->matrix[i];
  a->matrix[i] = a->matrix[j];
  a->matrix[j] = row;
}
