#include "s21_test.h"

START_TEST(create_0_0) {
  matrix_t matrix = {0};
  int res = s21_create_matrix(0, 0, &matrix);
  ck_assert_int_eq(res, MATRIX_ERROR);
  s21_remove_matrix(&matrix);
}

START_TEST(create_null) {
  int res = s21_create_matrix(3, 3, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}
END_TEST

START_TEST(create_1_minus_1) {
  matrix_t matrix = {0};
  int res = s21_create_matrix(1, -1, &matrix);
  ck_assert_int_eq(res, MATRIX_ERROR);
  s21_remove_matrix(&matrix);
}

START_TEST(create_1_1) {
  matrix_t matrix = {0};
  int res = s21_create_matrix(1, 1, &matrix);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(matrix.rows, matrix.columns);
  ck_assert_double_eq_tol(matrix.matrix[0][0], 0, ACCURACY);

  s21_remove_matrix(&matrix);
}
END_TEST

START_TEST(create_5_3) {
  matrix_t matrix = {0};
  int res = s21_create_matrix(5, 3, &matrix);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(matrix.rows, 5);
  ck_assert_int_eq(matrix.columns, 3);
  s21_remove_matrix(&matrix);
}
END_TEST

Suite *s21_create_matrix_suite(void) {
  Suite *s = suite_create("s21_create_matrix_suite\n");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, create_0_0);
  tcase_add_test(tc_core, create_null);
  tcase_add_test(tc_core, create_1_minus_1);
  tcase_add_test(tc_core, create_1_1);
  tcase_add_test(tc_core, create_5_3);

  suite_add_tcase(s, tc_core);
  return s;
}