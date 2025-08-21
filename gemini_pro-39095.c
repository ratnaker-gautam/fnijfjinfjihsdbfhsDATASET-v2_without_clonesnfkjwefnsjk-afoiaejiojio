//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: surprised
#include <stdio.h>

int main(void) {
  // Declare and initialize two matrices
  int matrix1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int matrix2[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};

  // Perform matrix addition
  int matrix_sum[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      matrix_sum[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }

  // Print the matrix addition result
  printf("Matrix Addition Result:\n");
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      printf("%d ", matrix_sum[i][j]);
    }
    printf("\n");
  }

  // Perform matrix subtraction
  int matrix_diff[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      matrix_diff[i][j] = matrix1[i][j] - matrix2[i][j];
    }
  }

  // Print the matrix subtraction result
  printf("Matrix Subtraction Result:\n");
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      printf("%d ", matrix_diff[i][j]);
    }
    printf("\n");
  }

  // Perform matrix multiplication
  int matrix_product[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      matrix_product[i][j] = 0;
      for (int k = 0; k < 3; ++k) {
        matrix_product[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }

  // Print the matrix multiplication result
  printf("Matrix Multiplication Result:\n");
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      printf("%d ", matrix_product[i][j]);
    }
    printf("\n");
  }

  // Perform matrix transpose
  int matrix_transpose[3][3];
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      matrix_transpose[i][j] = matrix1[j][i];
    }
  }

  // Print the matrix transpose result
  printf("Matrix Transpose Result:\n");
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      printf("%d ", matrix_transpose[i][j]);
    }
    printf("\n");
  }

  return 0;
}