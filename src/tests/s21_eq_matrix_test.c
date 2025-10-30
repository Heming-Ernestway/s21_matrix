#include "s21_test.h"

START_TEST(eq_null) {
  int res = s21_eq_matrix(NULL, NULL);
  ck_assert_int_eq(res, FAILURE);
}

START_TEST(eq_non_equal_columns) {
  matrix_t A = {0};
  matrix_t B = {0};

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 3, &B);

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}

START_TEST(eq_equal) {
  matrix_t A = {0};
  matrix_t B = {0};

  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 2, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, SUCCESS);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(eq_non_equal) {
  matrix_t A = {0};
  matrix_t B = {0};

  s21_create_matrix(3, 3, &A);
  s21_create_matrix(3, 3, &B);

  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  B.matrix[0][0] = 3;
  B.matrix[0][1] = 1;
  B.matrix[0][2] = 5;
  B.matrix[1][0] = 0;
  B.matrix[1][1] = -5;
  B.matrix[1][2] = 4;
  B.matrix[2][0] = 7;
  B.matrix[2][1] = 9;
  B.matrix[2][2] = 1;

  int res = s21_eq_matrix(&A, &B);
  ck_assert_int_eq(res, FAILURE);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_eq_matrix_suite(void) {
  Suite *s = suite_create("s21_eq_matrix_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, eq_null);
  tcase_add_test(tc_core, eq_non_equal_columns);
  tcase_add_test(tc_core, eq_equal);
  tcase_add_test(tc_core, eq_non_equal);

  suite_add_tcase(s, tc_core);
  return s;
}