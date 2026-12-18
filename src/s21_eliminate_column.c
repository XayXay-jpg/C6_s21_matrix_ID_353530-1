#include "s21_internal.h"

void s21_eliminate_column(s21_matrix *work, int k, s21_matrix *inverse) {
  double **m = work->matrix;
  int n = work->rows;
  double pivot = m[k][k];
  if (inverse) {
    for (int j = 0; j < n; ++j) {
      m[k][j] /= pivot;
      inverse->matrix[k][j] /= pivot;
    }
  }
  for (int i = inverse ? 0 : k + 1; i < n; ++i) {
    if (i != k) {
      double factor = m[i][k] / m[k][k];
      m[i][k] = 0.0;
      for (int j = k + 1; j < n; ++j) m[i][j] -= factor * m[k][j];
      if (inverse) {
        for (int j = 0; j < n; ++j)
          inverse->matrix[i][j] -= factor * inverse->matrix[k][j];
      }
    }
  }
}
