#include "s21_internal.h"

void s21_fill_minor(const s21_matrix *a, int row, int col, s21_matrix *minor) {
  for (int i = 0; i < minor->rows; ++i) {
    for (int j = 0; j < minor->columns; ++j)
      minor->matrix[i][j] = a->matrix[i + (i >= row)][j + (j >= col)];
  }
}
