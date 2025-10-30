#include "s21_test.h"

START_TEST(sub_matrix_null) {
  int res = s21_sub_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}

START_TEST(sub_matrix_non_equal_columns) {
  matrix_t A = {0};
  matrix_t B = {0};

  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 2, &B);

  int res = s21_sub_matrix(&A, &B, &A);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}

START_TEST(sub_matrix_2_3) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  s21_create_matrix(2, 3, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;

  B.matrix[0][0] = 4;
  B.matrix[0][1] = 5;
  B.matrix[0][2] = 6;

  expected.matrix[0][0] = -3;
  expected.matrix[0][1] = -3;
  expected.matrix[0][2] = -3;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sub_matrix_1_1) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &B);
  s21_create_matrix(1, 1, &expected);

  A.matrix[0][0] = 1;

  B.matrix[0][0] = 1;

  expected.matrix[0][0] = 0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sub_matrix_2_2) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  expected.matrix[0][0] = 0;
  expected.matrix[0][1] = 0;
  expected.matrix[1][0] = 0;
  expected.matrix[1][1] = 0;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sub_matrix_4_4) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &B);
  s21_create_matrix(4, 4, &expected);

  A.matrix[0][0] = 5;
  A.matrix[0][1] = 7;
  A.matrix[0][2] = 9;
  A.matrix[0][3] = 3;

  B.matrix[0][0] = 2;
  B.matrix[0][1] = 5;
  B.matrix[0][2] = 1;
  B.matrix[0][3] = 2;

  expected.matrix[0][0] = 3;
  expected.matrix[0][1] = 2;
  expected.matrix[0][2] = 8;
  expected.matrix[0][3] = 1;

  int res = s21_sub_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_sub_matrix_suite(void) {
  Suite *s = suite_create("s21_sub_matrix_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, sub_matrix_null);
  tcase_add_test(tc_core, sub_matrix_non_equal_columns);
  tcase_add_test(tc_core, sub_matrix_2_3);
  tcase_add_test(tc_core, sub_matrix_1_1);
  tcase_add_test(tc_core, sub_matrix_2_2);
  tcase_add_test(tc_core, sub_matrix_4_4);

  suite_add_tcase(s, tc_core);
  return s;
}
