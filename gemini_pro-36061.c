//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

int main() {
  // Matrix A
  int matrix_a[ROWS][COLS] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
  };

  // Matrix B
  int matrix_b[ROWS][COLS] = {
    {9, 8, 7},
    {6, 5, 4},
    {3, 2, 1}
  };

  // Matrix C, the result of A + B
  int matrix_c[ROWS][COLS];

  // Perform matrix addition
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix_c[i][j] = matrix_a[i][j] + matrix_b[i][j];
    }
  }

  // Print the result matrix C
  printf("Matrix C (A + B):\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrix_c[i][j]);
    }
    printf("\n");
  }

  // Matrix D, the result of A * B
  int matrix_d[ROWS][COLS];

  // Perform matrix multiplication
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix_d[i][j] = 0;
      for (int k = 0; k < ROWS; k++) {
        matrix_d[i][j] += matrix_a[i][k] * matrix_b[k][j];
      }
    }
  }

  // Print the result matrix D
  printf("Matrix D (A * B):\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrix_d[i][j]);
    }
    printf("\n");
  }

  // Matrix E, the transpose of A
  int matrix_e[ROWS][COLS];

  // Perform matrix transposition
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix_e[i][j] = matrix_a[j][i];
    }
  }

  // Print the result matrix E
  printf("Matrix E (Transpose of A):\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrix_e[i][j]);
    }
    printf("\n");
  }

  // End of program
  return 0;
}