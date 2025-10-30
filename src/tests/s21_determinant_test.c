#include "s21_test.h"

START_TEST(null_matrix) {
  int res = s21_determinant(NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}
END_TEST

START_TEST(non_square_matrix) {
  matrix_t A = {0};
  double expected = 0;
  s21_create_matrix(2, 3, &A);
  int res = s21_determinant(&A, &expected);
  ck_assert_int_eq(res, CALCULATION_ERROR);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(matrix_1_1) {
  matrix_t matrix = {0};
  double result, expected;

  s21_create_matrix(1, 1, &matrix);
  matrix.matrix[0][0] = 3;
  expected = 3;

  int res = s21_determinant(&matrix, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result, expected, ACCURACY);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(matrix_2_2) {
  matrix_t matrix = {0};
  double result, expected;

  s21_create_matrix(2, 2, &matrix);
  matrix.matrix[0][0] = 1;
  matrix.matrix[0][1] = 2;
  matrix.matrix[1][0] = 3;
  matrix.matrix[1][1] = 4;
  expected = -2;

  int res = s21_determinant(&matrix, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_double_eq_tol(result, expected, ACCURACY);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(matrix_3_3) {
  matrix_t matrix = {0};
  double result, expected = -184;
  s21_create_matrix(3, 3, &matrix);

  matrix.matrix[0][0] = 7;
  matrix.matrix[0][1] = 1;
  matrix.matrix[0][2] = 8;
  matrix.matrix[1][0] = 5;
  matrix.matrix[1][1] = 4;
  matrix.matrix[1][2] = 9;
  matrix.matrix[2][0] = 1;
  matrix.matrix[2][1] = 9;
  matrix.matrix[2][2] = 2;

  int res = s21_determinant(&matrix, &result);
  ck_assert_double_eq_tol(result, expected, ACCURACY);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(matrix_4_4) {
  matrix_t matrix = {0};
  double result, expected = -587.84078;
  s21_create_matrix(4, 4, &matrix);

  matrix.matrix[0][0] = -8.124;
  matrix.matrix[0][1] = 3.15;
  matrix.matrix[0][2] = 3.625;
  matrix.matrix[0][3] = 1.1;
  matrix.matrix[1][0] = 0.1;
  matrix.matrix[1][1] = 5.156;
  matrix.matrix[1][2] = 3.67;
  matrix.matrix[1][3] = 0.1;
  matrix.matrix[2][0] = -9.1;
  matrix.matrix[2][1] = 3;
  matrix.matrix[2][2] = 7;
  matrix.matrix[2][3] = 1;
  matrix.matrix[3][0] = 1;
  matrix.matrix[3][1] = 2;
  matrix.matrix[3][2] = 3;
  matrix.matrix[3][3] = 4;

  int res = s21_determinant(&matrix, &result);
  ck_assert_double_eq_tol(result, expected, ACCURACY);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&matrix);
}
END_TEST

Suite *s21_determinant_suite(void) {
  Suite *s = suite_create("s21_determinant_suite\n");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, null_matrix);
  tcase_add_test(tc_core, non_square_matrix);
  tcase_add_test(tc_core, matrix_1_1);
  tcase_add_test(tc_core, matrix_2_2);
  tcase_add_test(tc_core, matrix_3_3);
  tcase_add_test(tc_core, matrix_4_4);

  suite_add_tcase(s, tc_core);
  return s;
}