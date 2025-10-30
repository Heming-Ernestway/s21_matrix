#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
  int res = OK;
  if (result == NULL || rows <= 0 || columns <= 0)
    res = MATRIX_ERROR;
  else {
    result->rows = rows;
    result->columns = columns;
    result->matrix = (double **)calloc(rows, sizeof(double *));
    if (result->matrix) {
      for (int i = 0; i < rows; i++) {
        result->matrix[i] = (double *)calloc(columns, sizeof(double));
      }
    }
  }
  return res;
}

void s21_remove_matrix(matrix_t *A) {
  if (A->matrix != NULL) {
    for (int i = 0; i < A->rows; i++) {
      free(A->matrix[i]);
    }
    free(A->matrix);
    A->matrix = NULL;
  }
}

int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  int res = SUCCESS;
  if (matrix_is_valid(A) != OK || matrix_is_valid(B) != OK ||
      !sizes_are_equal(A, B))
    res = FAILURE;
  else {
    for (int i = 0; i < A->rows && res; i++) {
      for (int j = 0; j < A->columns && res; j++) {
        if (fabs(A->matrix[i][j] - B->matrix[i][j]) > ACCURACY) res = FAILURE;
      }
    }
  }
  return res;
}

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || matrix_is_valid(B) != OK || !result)
    res = MATRIX_ERROR;
  else if (!sizes_are_equal(A, B))
    res = CALCULATION_ERROR;
  else if (s21_create_matrix(A->rows, A->columns, result) == OK) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
      }
    }
  }
  return res;
}

int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || matrix_is_valid(B) != OK || !result)
    res = MATRIX_ERROR;
  else if (!sizes_are_equal(A, B))
    res = CALCULATION_ERROR;
  else if (s21_create_matrix(A->rows, A->columns, result) == OK) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
      }
    }
  }
  return res;
}

int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  int res = OK;

  if (matrix_is_valid(A) != OK || !result)
    res = MATRIX_ERROR;
  else if (s21_create_matrix(A->rows, A->columns, result) == OK) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = A->matrix[i][j] * number;
      }
    }
  }
  return res;
}

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || matrix_is_valid(B) != OK || !result)
    res = MATRIX_ERROR;
  else if (A->columns != B->rows)
    res = CALCULATION_ERROR;
  else if (s21_create_matrix(A->rows, B->columns, result) == OK) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < B->columns; j++) {
        for (int k = 0; k < A->columns; k++) {
          result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
        }
      }
    }
  }
  return res;
}

int s21_transpose(matrix_t *A, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || !result)
    res = MATRIX_ERROR;
  else if (s21_create_matrix(A->columns, A->rows, result) == OK) {
    for (int i = 0; i < A->columns; i++) {
      for (int j = 0; j < A->rows; j++) {
        result->matrix[i][j] = A->matrix[j][i];
      }
    }
  }
  return res;
}

int s21_determinant(matrix_t *A, double *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || !result)
    res = MATRIX_ERROR;
  else if (A->rows != A->columns)
    res = CALCULATION_ERROR;
  else
    *result = calculate_determinant(A);
  return res;
}

double calculate_determinant(matrix_t *A) {
  double determinant = 0;
  if (A->rows == 1)
    determinant = A->matrix[0][0];
  else if (A->rows == 2)
    determinant =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  else {
    int sign = 1;
    for (int i = 0; i < A->columns; i++) {
      matrix_t smaller = {0};
      s21_create_smaller_matrix(A, &smaller, 0, i);
      determinant += sign * A->matrix[0][i] * calculate_determinant(&smaller);
      sign = -sign;
      s21_remove_matrix(&smaller);
    }
  }
  return determinant;
}

void s21_create_smaller_matrix(matrix_t *A, matrix_t *smaller, int row,
                               int column) {
  s21_create_matrix(A->rows - 1, A->columns - 1, smaller);
  int r = 0, c = 0;
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (i != row && j != column) {
        smaller->matrix[r][c] = A->matrix[i][j];
        c++;
        if (c == A->columns - 1) {
          r++;
          c = 0;
        }
      }
    }
  }
}

int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || !result)
    res = MATRIX_ERROR;
  else if (A->rows != A->columns)
    res = CALCULATION_ERROR;
  else if (A->rows == 1) {
    s21_create_matrix(A->rows, A->columns, result);
    result->matrix[0][0] = 1.0;
  } else {
    s21_create_matrix(A->rows, A->columns, result);
    for (int i = 0; i < result->rows; i++) {
      for (int j = 0; j < result->columns; j++) {
        matrix_t smaller = {0};
        double determinant = 0;
        s21_create_smaller_matrix(A, &smaller, i, j);
        s21_determinant(&smaller, &determinant);
        result->matrix[i][j] = pow(-1, i + j) * determinant;
        s21_remove_matrix(&smaller);
      }
    }
  }
  return res;
}

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int res = OK;
  if (matrix_is_valid(A) != OK || !result)
    res = MATRIX_ERROR;
  else if (A->rows != A->columns)
    res = CALCULATION_ERROR;
  else if (A->rows == 1 && A->matrix[0][0] != 0) {
    s21_create_matrix(A->rows, A->rows, result);
    result->matrix[0][0] = 1.0 / A->matrix[0][0];
  } else {
    double determinant = 0;
    if (s21_determinant(A, &determinant) == OK && determinant != 0) {
      matrix_t complements = {0};
      matrix_t transposed_complements = {0};
      s21_calc_complements(A, &complements);
      s21_transpose(&complements, &transposed_complements);
      double number = 1.0 / determinant;
      s21_mult_number(&transposed_complements, number, result);
      s21_remove_matrix(&complements);
      s21_remove_matrix(&transposed_complements);
    } else
      res = CALCULATION_ERROR;
  }
  return res;
}

int sizes_are_equal(matrix_t *A, matrix_t *B) {
  return A->rows == B->rows && A->columns == B->columns;
}

int matrix_is_valid(matrix_t *A) {
  int res = OK;
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0) res = MATRIX_ERROR;
  return res;
}