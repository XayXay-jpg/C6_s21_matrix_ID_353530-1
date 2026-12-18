#ifndef S21_INTERNAL_H_
#define S21_INTERNAL_H_

#include <math.h>
#include <stdlib.h>

#include "s21_matrix.h"

int s21_valid(const s21_matrix *a);
int s21_add_scaled(s21_matrix *a, s21_matrix *b, int sign, s21_matrix *result);
int s21_reduce(s21_matrix *a, double *det, s21_matrix *inverse);
void s21_eliminate_column(s21_matrix *work, int k, s21_matrix *inverse);
void s21_swap_rows(s21_matrix *a, int i, int j);
void s21_fill_minor(const s21_matrix *a, int row, int col, s21_matrix *minor);

#endif  // S21_INTERNAL_H_
