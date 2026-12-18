#include "s21_internal.h"

int s21_sub_matrix(s21_matrix *A, s21_matrix *B, s21_matrix *result) {
  return s21_add_scaled(A, B, -1, result);
}
