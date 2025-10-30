#include "s21_test.h"

void run_test(Suite* test) {
  SRunner* sr = srunner_create(test);
  printf("\n");
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  srunner_free(sr);
}

int main() {
  run_test(s21_create_matrix_suite());
  run_test(s21_remove_matrix_suite());
  run_test(s21_eq_matrix_suite());
  run_test(s21_sum_matrix_suite());
  run_test(s21_sub_matrix_suite());
  run_test(s21_mult_number_suite());
  run_test(s21_mult_matrix_suite());
  run_test(s21_transpose_suite());
  run_test(s21_calc_complements_suite());
  run_test(s21_determinant_suite());
  run_test(s21_inverse_matrix_suite());
}
