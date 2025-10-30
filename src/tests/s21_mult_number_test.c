#include "s21_test.h"

START_TEST(mult_number_null) {
  int res = s21_mult_number(NULL, 0, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}

START_TEST(mult_number_2_1) {
  matrix_t A = {0};
  matrix_t result, expected;
  double number = 3;

  s21_create_matrix(2, 1, &A);
  s21_create_matrix(2, 1, &expected);

  A.matrix[0][0] = 1;
  A.matrix[1][0] = 2;

  expected.matrix[0][0] = 3;
  expected.matrix[1][0] = 6;

  int res = s21_mult_number(&A, number, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(mult_number_3_3) {
  matrix_t A = {0};
  matrix_t result, expected;
  double number = 0.5;

  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &expected);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = 0;
  A.matrix[0][2] = 7;
  A.matrix[1][0] = 5;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = -9;
  A.matrix[2][2] = 1.5;

  expected.matrix[0][0] = 1.5;
  expected.matrix[0][1] = 0;
  expected.matrix[0][2] = 3.5;
  expected.matrix[1][0] = 2.5;
  expected.matrix[1][1] = 2;
  expected.matrix[1][2] = 1.5;
  expected.matrix[2][0] = 3.5;
  expected.matrix[2][1] = -4.5;
  expected.matrix[2][2] = 0.75;

  int res = s21_mult_number(&A, number, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(mult_number_2_5) {
  matrix_t A = {0};
  matrix_t result, expected;
  double number = 1.7;

  s21_create_matrix(2, 5, &A);
  s21_create_matrix(2, 5, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[0][3] = 4;
  A.matrix[0][4] = 5;
  A.matrix[1][0] = 6;
  A.matrix[1][1] = 7;
  A.matrix[1][2] = 8;
  A.matrix[1][3] = 9;
  A.matrix[1][4] = 10;

  expected.matrix[0][0] = 1.7;
  expected.matrix[0][1] = 3.4;
  expected.matrix[0][2] = 5.1;
  expected.matrix[0][3] = 6.8;
  expected.matrix[0][4] = 8.5;
  expected.matrix[1][0] = 10.2;
  expected.matrix[1][1] = 11.9;
  expected.matrix[1][2] = 13.6;
  expected.matrix[1][3] = 15.3;
  expected.matrix[1][4] = 17;

  int res = s21_mult_number(&A, number, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, mult_number_null);
  tcase_add_test(tc_core, mult_number_2_1);
  tcase_add_test(tc_core, mult_number_3_3);
  tcase_add_test(tc_core, mult_number_2_5);

  suite_add_tcase(s, tc_core);
  return s;
}
