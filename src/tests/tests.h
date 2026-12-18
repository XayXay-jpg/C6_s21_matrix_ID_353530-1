#ifndef TESTS_TESTS_H_
#define TESTS_TESTS_H_

#include <check.h>
#include <limits.h>
#include <math.h>

#include "s21_matrix.h"

s21_matrix s21_fixture(int rows, int cols, const double *values);
void s21_assert_matrix(const s21_matrix *a, int rows, int cols,
                       const double *values);

void s21_register_create_matrix(TCase *tc);
void s21_register_remove_matrix(TCase *tc);
void s21_register_eq_matrix(TCase *tc);
void s21_register_mult_number(TCase *tc);
void s21_register_mult_matrix(TCase *tc);
void s21_register_transpose(TCase *tc);
void s21_register_determinant(TCase *tc);
void s21_register_calc_complements(TCase *tc);
void s21_register_inverse_matrix(TCase *tc);
void s21_register_sum_matrix(TCase *tc);
void s21_register_sub_matrix(TCase *tc);

#endif  // TESTS_TESTS_H_
