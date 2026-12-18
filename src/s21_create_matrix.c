#include <stdint.h>

#include "s21_internal.h"

int s21_create_matrix(int rows, int columns, s21_matrix *result) {
  if (!result) return S21_INVALID;
  *result = (s21_matrix){0};
  if (rows <= 0 || columns <= 0 ||
      (size_t)rows > SIZE_MAX / sizeof(double) / columns)
    return S21_INVALID;

  result->matrix = calloc(rows, sizeof(double *));
  if (!result->matrix) return S21_INVALID;

  int status = S21_OK;
  result->columns = columns;
  while (result->rows < rows && status == S21_OK) {
    double *row = calloc(columns, sizeof(double));
    if (row)
      result->matrix[result->rows++] = row;
    else
      status = S21_INVALID;
  }
  if (status != S21_OK) s21_remove_matrix(result);
  return status;
}
