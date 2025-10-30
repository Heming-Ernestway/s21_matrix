#include "s21_test.h"

START_TEST(inverse_matrix_null) {
  int res = s21_inverse_matrix(NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}
END_TEST

START_TEST(inverse_matrix_zero) {
  matrix_t A = {0};
  matrix_t result = {0};
  s21_create_matrix(3, 3, &A);

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(inverse_matrix_1_1) {
  matrix_t A = {0};
  matrix_t result, expected = {0};

  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &expected);

  A.matrix[0][0] = 5;

  expected.matrix[0][0] = 1.0 / 5;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_matrix_3_1) {
  matrix_t A = {0};
  matrix_t result = {0};

  s21_create_matrix(3, 1, &A);

  A.matrix[0][0] = 1;
  A.matrix[1][0] = 2;
  A.matrix[2][0] = 3;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(inverse_matrix_2_2) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = -2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = -4;

  expected.matrix[0][0] = -2;
  expected.matrix[0][1] = 1;
  expected.matrix[1][0] = -1.5;
  expected.matrix[1][1] = 0.5;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_matrix_2_2_negative_determinant) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 0;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 3;

  expected.matrix[0][0] = -1.5;
  expected.matrix[0][1] = 0.5;
  expected.matrix[1][0] = 1;
  expected.matrix[1][1] = 0;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(inverse_matrix_4_4) {
  matrix_t A = {0};
  matrix_t result, expected;

  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &expected);

  A.matrix[0][0] = -1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 4;
  A.matrix[1][0] = 5;
  A.matrix[1][1] = 6;
  A.matrix[1][2] = 7;
  A.matrix[1][3] = 8;
  A.matrix[2][0] = 9;
  A.matrix[2][1] = -10;
  A.matrix[2][2] = 11;
  A.matrix[2][3] = -12;
  A.matrix[3][0] = 13;
  A.matrix[3][1] = 14;
  A.matrix[3][2] = 15;
  A.matrix[3][3] = 16;

  expected.matrix[0][0] = -0.5;
  expected.matrix[0][1] = 0.75;
  expected.matrix[0][2] = 0;
  expected.matrix[0][3] = -0.25;
  expected.matrix[1][0] = 6.0 / 11;
  expected.matrix[1][1] = -161.0 / 88;
  expected.matrix[1][2] = -1.0 / 44;
  expected.matrix[1][3] = 67.0 / 88;
  expected.matrix[2][0] = 9.0 / 22;
  expected.matrix[2][1] = -13.0 / 22;
  expected.matrix[2][2] = 1.0 / 22;
  expected.matrix[2][3] = 5.0 / 22;
  expected.matrix[3][0] = -5.0 / 11;
  expected.matrix[3][1] = 17.0 / 11;
  expected.matrix[3][2] = -1.0 / 44;
  expected.matrix[3][3] = -27.0 / 44;

  int res = s21_inverse_matrix(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_inverse_matrix_suite(void) {
  Suite *s = suite_create("s21_inverse_matrix_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, inverse_matrix_null);
  tcase_add_test(tc_core, inverse_matrix_zero);
  tcase_add_test(tc_core, inverse_matrix_1_1);
  tcase_add_test(tc_core, inverse_matrix_3_1);
  tcase_add_test(tc_core, inverse_matrix_2_2);
  tcase_add_test(tc_core, inverse_matrix_2_2_negative_determinant);
  tcase_add_test(tc_core, inverse_matrix_4_4);

  suite_add_tcase(s, tc_core);
  return s;
}
