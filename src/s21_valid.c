#include "s21_internal.h"

int s21_valid(const s21_matrix *a) {
  int valid = a && a->matrix && a->rows > 0 && a->columns > 0;
  for (int i = 0; valid && i < a->rows; ++i) valid = a->matrix[i] != NULL;
  return valid;
}
