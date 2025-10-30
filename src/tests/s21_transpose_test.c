#include "s21_test.h"

START_TEST(transpose_null) {
  int res = s21_transpose(NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}

START_TEST(transpose_1_1) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &expected);

  A.matrix[0][0] = 3;

  expected.matrix[0][0] = 3;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(transpose_2_3) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(3, 2, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  expected.matrix[0][0] = 1;
  expected.matrix[0][1] = 4;
  expected.matrix[1][0] = 2;
  expected.matrix[1][1] = 5;
  expected.matrix[2][0] = 3;
  expected.matrix[2][1] = 6;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(transpose_4_1) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(4, 1, &A);
  s21_create_matrix(1, 4, &expected);

  A.matrix[0][0] = 5;
  A.matrix[1][0] = 6;
  A.matrix[2][0] = 7;
  A.matrix[3][0] = 8;

  expected.matrix[0][0] = 5;
  expected.matrix[0][1] = 6;
  expected.matrix[0][2] = 7;
  expected.matrix[0][3] = 8;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(transpose_2_2) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = -4;

  expected.matrix[0][0] = 3;
  expected.matrix[0][1] = 1;
  expected.matrix[1][0] = -2;
  expected.matrix[1][1] = -4;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(transpose_4_4) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 4;
  A.matrix[1][0] = 5;
  A.matrix[1][1] = 6;
  A.matrix[1][2] = 7;
  A.matrix[1][3] = 8;
  A.matrix[2][0] = 9;
  A.matrix[2][1] = 10;
  A.matrix[2][2] = 11;
  A.matrix[2][3] = 12;
  A.matrix[3][0] = 13;
  A.matrix[3][1] = 14;
  A.matrix[3][2] = 15;
  A.matrix[3][3] = 16;

  expected.matrix[0][0] = 1;
  expected.matrix[0][1] = 5;
  expected.matrix[0][2] = 9;
  expected.matrix[0][3] = 13;
  expected.matrix[1][0] = 2;
  expected.matrix[1][1] = 6;
  expected.matrix[1][2] = 10;
  expected.matrix[1][3] = 14;
  expected.matrix[2][0] = 3;
  expected.matrix[2][1] = 7;
  expected.matrix[2][2] = 11;
  expected.matrix[2][3] = 15;
  expected.matrix[3][0] = 4;
  expected.matrix[3][1] = 8;
  expected.matrix[3][2] = 12;
  expected.matrix[3][3] = 16;

  int res = s21_transpose(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_transpose_suite(void) {
  Suite *s = suite_create("s21_transpose_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, transpose_null);
  tcase_add_test(tc_core, transpose_1_1);
  tcase_add_test(tc_core, transpose_2_3);
  tcase_add_test(tc_core, transpose_4_1);
  tcase_add_test(tc_core, transpose_2_2);
  tcase_add_test(tc_core, transpose_4_4);

  suite_add_tcase(s, tc_core);
  return s;
}
