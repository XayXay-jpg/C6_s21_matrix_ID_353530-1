#include <float.h>

#include "s21_internal.h"

// Gaussian elimination for det, Gauss-Jordan on [A | I] for the inverse.
int s21_reduce(s21_matrix *a, double *det, s21_matrix *inverse) {
  s21_matrix work;
  int status = s21_mult_number(a, 1.0, &work);
  if (status != S21_OK) return status;

  int n = a->rows;
  double **m = work.matrix;
  double product = 1.0;
  int singular = 0;
  for (int k = 0; k < n && !singular; ++k) {
    int pivot = k;
    for (int i = k + 1; i < n; ++i) {
      if (fabs(m[i][k]) > fabs(m[pivot][k])) pivot = i;
    }
    if (pivot != k) {
      s21_swap_rows(&work, k, pivot);
      if (inverse) s21_swap_rows(inverse, k, pivot);
      product = -product;
    }
    // Scale the roundoff bound by the original column's 1-norm.
    double tolerance = 0.0;
    for (int i = 0; i < n; ++i)
      tolerance += DBL_EPSILON * n * fabs(a->matrix[i][k]);
    singular = fabs(m[k][k]) <= tolerance;
    if (!singular) {
      product *= m[k][k];
      s21_eliminate_column(&work, k, inverse);
    }
  }
  if (det) *det = singular ? 0.0 : product;
  if (inverse && singular) status = S21_CALC_ERROR;
  s21_remove_matrix(&work);
  return status;
}
