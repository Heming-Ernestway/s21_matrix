#include "s21_test.h"

START_TEST(sum_matrix_null) {
  int res = s21_sum_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}

START_TEST(sum_matrix_non_equal_columns) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result = {0};

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 1, &B);

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&result);
}

START_TEST(sum_matrix_2_3) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 3, &B);
  s21_create_matrix(2, 3, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  B.matrix[0][0] = 3;
  B.matrix[0][1] = 4;
  B.matrix[0][2] = 5;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 0;
  B.matrix[1][2] = 8;

  expected.matrix[0][0] = 4;
  expected.matrix[0][1] = 6;
  expected.matrix[0][2] = 8;
  expected.matrix[1][0] = 11;
  expected.matrix[1][1] = 5;
  expected.matrix[1][2] = 14;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sum_matrix_3_1) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(3, 1, &A);
  s21_create_matrix(3, 1, &B);
  s21_create_matrix(3, 1, &expected);

  A.matrix[0][0] = 3;
  A.matrix[1][0] = 5;
  A.matrix[2][0] = 7;

  B.matrix[0][0] = 1;
  B.matrix[1][0] = 2;
  B.matrix[2][0] = 3;

  expected.matrix[0][0] = 4;
  expected.matrix[1][0] = 7;
  expected.matrix[2][0] = 10;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sum_matrix_2_2) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = -3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 3;
  B.matrix[0][1] = 4;
  B.matrix[1][0] = 5;
  B.matrix[1][1] = 6;

  expected.matrix[0][0] = 2;
  expected.matrix[0][1] = 6;
  expected.matrix[1][0] = 2;
  expected.matrix[1][1] = 10;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(sum_matrix_5_2) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(5, 2, &A);
  s21_create_matrix(5, 2, &B);
  s21_create_matrix(5, 2, &expected);

  A.matrix[0][0] = 1.1;
  A.matrix[0][1] = 2.5;
  A.matrix[1][0] = 3.3;
  A.matrix[1][1] = 4.1;
  A.matrix[2][0] = 5.7;
  A.matrix[2][1] = 6.8;
  A.matrix[3][0] = 7.5;
  A.matrix[3][1] = 8.9;
  A.matrix[4][0] = 9.1;
  A.matrix[4][1] = 10.5;

  B.matrix[0][0] = 1.2;
  B.matrix[0][1] = 2.3;
  B.matrix[1][0] = 3.4;
  B.matrix[1][1] = 4.5;
  B.matrix[2][0] = 5.6;
  B.matrix[2][1] = 6.7;
  B.matrix[3][0] = 7.8;
  B.matrix[3][1] = 8.9;
  B.matrix[4][0] = 9.0;
  B.matrix[4][1] = 10.1;

  expected.matrix[0][0] = 2.3;
  expected.matrix[0][1] = 4.8;
  expected.matrix[1][0] = 6.7;
  expected.matrix[1][1] = 8.6;
  expected.matrix[2][0] = 11.3;
  expected.matrix[2][1] = 13.5;
  expected.matrix[3][0] = 15.3;
  expected.matrix[3][1] = 17.8;
  expected.matrix[4][0] = 18.1;
  expected.matrix[4][1] = 20.6;

  int res = s21_sum_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_sum_matrix_suite(void) {
  Suite *s = suite_create("s21_sum_matrix_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, sum_matrix_null);
  tcase_add_test(tc_core, sum_matrix_non_equal_columns);
  tcase_add_test(tc_core, sum_matrix_2_3);
  tcase_add_test(tc_core, sum_matrix_3_1);
  tcase_add_test(tc_core, sum_matrix_2_2);
  tcase_add_test(tc_core, sum_matrix_5_2);

  suite_add_tcase(s, tc_core);
  return s;
}
