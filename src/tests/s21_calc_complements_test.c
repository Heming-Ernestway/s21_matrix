#include "s21_test.h"

START_TEST(calc_complements_null) {
  int res = s21_calc_complements(NULL, NULL);
  ck_assert_int_eq(res, MATRIX_ERROR);
}
END_TEST

START_TEST(calc_complements_1_1) {
  matrix_t A = {0};
  matrix_t result, expected;
  s21_create_matrix(1, 1, &A);
  s21_create_matrix(1, 1, &expected);

  A.matrix[0][0] = 5;

  expected.matrix[0][0] = 1;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);
  ck_assert_int_eq(s21_eq_matrix(&result, &expected), SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}

START_TEST(calc_complements_1_3) {
  matrix_t A = {0};
  matrix_t result = {0};

  s21_create_matrix(1, 3, &A);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, CALCULATION_ERROR);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(calc_complements_2_2) {
  matrix_t A = {0};
  matrix_t result = {0}, expected = {0};

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &expected);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  expected.matrix[0][0] = 4;
  expected.matrix[0][1] = -3;
  expected.matrix[1][0] = -2;
  expected.matrix[1][1] = 1;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

START_TEST(calc_complements_3_3) {
  matrix_t A = {0};
  matrix_t result = {0}, expected = {0};

  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &expected);

  A.matrix[0][0] = 3;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 5;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 8;
  A.matrix[1][2] = 7;
  A.matrix[2][0] = 8;
  A.matrix[2][1] = 9;
  A.matrix[2][2] = 3;

  expected.matrix[0][0] = -39;
  expected.matrix[0][1] = 53;
  expected.matrix[0][2] = -55;
  expected.matrix[1][0] = 39;
  expected.matrix[1][1] = -31;
  expected.matrix[1][2] = -11;
  expected.matrix[2][0] = -26;
  expected.matrix[2][1] = -16;
  expected.matrix[2][2] = 22;

  int res = s21_calc_complements(&A, &result);
  ck_assert_int_eq(res, OK);

  s21_remove_matrix(&A);
  s21_remove_matrix(&expected);
  s21_remove_matrix(&result);
}
END_TEST

Suite *s21_calc_complements_suite(void) {
  Suite *s = suite_create("calc_complements\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, calc_complements_null);
  tcase_add_test(tc_core, calc_complements_1_1);
  tcase_add_test(tc_core, calc_complements_1_3);
  tcase_add_test(tc_core, calc_complements_2_2);
  tcase_add_test(tc_core, calc_complements_3_3);

  suite_add_tcase(s, tc_core);
  return s;
}
