#include "s21_test.h"

START_TEST(remove_matrix_non_null) {
  matrix_t matrix = {0};

  s21_create_matrix(3, 3, &matrix);
  ck_assert_ptr_nonnull(matrix.matrix);

  s21_remove_matrix(&matrix);
  ck_assert_ptr_null(matrix.matrix);
}
END_TEST

START_TEST(remove_matrix_null) {
  matrix_t matrix = {0};
  s21_remove_matrix(&matrix);
  ck_assert_ptr_null(matrix.matrix);
}
END_TEST

Suite *s21_remove_matrix_suite(void) {
  Suite *s = suite_create("s21_remove_matrix_suite\n");

  TCase *tc_core = tcase_create("Core");
  tcase_add_test(tc_core, remove_matrix_non_null);
  tcase_add_test(tc_core, remove_matrix_null);

  suite_add_tcase(s, tc_core);
  return s;
}
