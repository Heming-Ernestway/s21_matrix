#ifndef S21_TEST_H
#define S21_TEST_H

#include "../s21_matrix.h"
#include "check.h"

void run_test(Suite *test);
Suite *s21_create_matrix_suite();
Suite *s21_remove_matrix_suite();
Suite *s21_eq_matrix_suite();
Suite *s21_sum_matrix_suite();
Suite *s21_sub_matrix_suite();
Suite *s21_mult_number_suite();
Suite *s21_mult_matrix_suite();
Suite *s21_transpose_suite();
Suite *s21_calc_complements_suite();
Suite *s21_determinant_suite();
Suite *s21_inverse_matrix_suite();

#endif