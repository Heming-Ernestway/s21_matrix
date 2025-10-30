#include "s21_test.h"

START_TEST(mult_matrix_by_null) {
  int res = s21_mult_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}

START_TEST(mult_matrix_non_equal_rows) {
  matrix_t A = {0};
  matrix_t B = {0};

  s21_create_matrix(4, 1, &A);
  s21_create_matrix(4, 4, &B);

  int res = s21_mult_matrix(&A, &B, &A);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}

START_TEST(mult_matrix_1_2) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(1, 2, &A);
  s21_create_matrix(2, 1, &B);
  s21_create_matrix(1, 1, &expected);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = 7;

  B.matrix[0][0] = 5;
  B.matrix[1][0] = 1;

  expected.matrix[0][0] = 22;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_3_1) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(3, 1, &A);
  s21_create_matrix(1, 3, &B);
  s21_create_matrix(3, 3, &expected);

  A.matrix[0][0] = 1;
  A.matrix[1][0] = 2;
  A.matrix[2][0] = 3;

  B.matrix[0][0] = 2;
  B.matrix[0][1] = 4;
  B.matrix[0][2] = 6;

  expected.matrix[0][0] = 2;
  expected.matrix[0][1] = 4;
  expected.matrix[0][2] = 6;
  expected.matrix[1][0] = 4;
  expected.matrix[1][1] = 8;
  expected.matrix[1][2] = 12;
  expected.matrix[2][0] = 6;
  expected.matrix[2][1] = 12;
  expected.matrix[2][2] = 18;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(mult_matrix_2_2) {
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

  B.matrix[0][0] = 5;
  B.matrix[0][1] = 6;
  B.matrix[1][0] = 7;
  B.matrix[1][1] = 8;

  expected.matrix[0][0] = 19;
  expected.matrix[0][1] = 22;
  expected.matrix[1][0] = 43;
  expected.matrix[1][1] = 50;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(s21_mult_matrix_4_4) {
  matrix_t A = {0};
  matrix_t B = {0};
  matrix_t result, expected;

  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &B);
  s21_create_matrix(4, 4, &expected);

  A.matrix[0][0] = 4;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 4;
  A.matrix[1][0] = 5;
  A.matrix[1][1] = 3;
  A.matrix[1][2] = 7;
  A.matrix[1][3] = 8;
  A.matrix[2][0] = 2;
  A.matrix[2][1] = -10;
  A.matrix[2][2] = 9;
  A.matrix[2][3] = 2;
  A.matrix[3][0] = 1;
  A.matrix[3][1] = 4;
  A.matrix[3][2] = 8;
  A.matrix[3][3] = 7;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[0][2] = 3;
  B.matrix[0][3] = 4;
  B.matrix[1][0] = 5;
  B.matrix[1][1] = 6;
  B.matrix[1][2] = 7;
  B.matrix[1][3] = 8;
  B.matrix[2][0] = 9;
  B.matrix[2][1] = 10;
  B.matrix[2][2] = 11;
  B.matrix[2][3] = 12;
  B.matrix[3][0] = 13;
  B.matrix[3][1] = 14;
  B.matrix[3][2] = 15;
  B.matrix[3][3] = 16;

  expected.matrix[0][0] = 88;
  expected.matrix[0][1] = 100;
  expected.matrix[0][2] = 112;
  expected.matrix[0][3] = 124;
  expected.matrix[1][0] = 187;
  expected.matrix[1][1] = 210;
  expected.matrix[1][2] = 233;
  expected.matrix[1][3] = 256;
  expected.matrix[2][0] = 59;
  expected.matrix[2][1] = 62;
  expected.matrix[2][2] = 65;
  expected.matrix[2][3] = 68;
  expected.matrix[3][0] = 184;
  expected.matrix[3][1] = 204;
  expected.matrix[3][2] = 224;
  expected.matrix[3][3] = 244;

  int res = s21_mult_matrix(&A, &B, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_mult_matrix_suite(void) {
  Suite *s = suite_create("s21_mult_matrix_suite\n");
  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, mult_matrix_by_null);
  tcase_add_test(tc_core, mult_matrix_non_equal_rows);
  tcase_add_test(tc_core, mult_matrix_1_2);
  tcase_add_test(tc_core, s21_mult_matrix_3_1);
  tcase_add_test(tc_core, mult_matrix_2_2);
  tcase_add_test(tc_core, s21_mult_matrix_4_4);

  suite_add_tcase(s, tc_core);
  return s;
}