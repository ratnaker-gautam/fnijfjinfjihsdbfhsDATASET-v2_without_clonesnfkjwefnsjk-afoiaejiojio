//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>

// Define the size of our matrices
#define ROWS 3
#define COLS 3

// Declare our matrices
int matrixA[ROWS][COLS] = {
  {1, 2, 3},
  {4, 5, 6},
  {7, 8, 9}
};

int matrixB[ROWS][COLS] = {
  {10, 11, 12},
  {13, 14, 15},
  {16, 17, 18}
};

int main() {
  // Matrix addition
  printf("Matrix Addition:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrixA[i][j] + matrixB[i][j]);
    }
    printf("\n");
  }

  printf("\n");

  // Matrix subtraction
  printf("Matrix Subtraction:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrixA[i][j] - matrixB[i][j]);
    }
    printf("\n");
  }

  printf("\n");

  // Matrix multiplication
  printf("Matrix Multiplication:\n");
  int result[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[i][j] = 0;
      for (int k = 0; k < COLS; k++) {
        result[i][j] += matrixA[i][k] * matrixB[k][j];
      }
    }
  }

  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", result[i][j]);
    }
    printf("\n");
  }

  return 0;
}