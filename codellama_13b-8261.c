//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: funny
/*
 * 🎉🎊🤩 Matrix Operations 🤩🎊🎉
 *
 * This program demonstrates some basic matrix operations in C.
 * It's a funny style, so you might want to laugh along with the code!
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 3

int main() {
  int i, j;
  int matrix1[MATRIX_SIZE][MATRIX_SIZE];
  int matrix2[MATRIX_SIZE][MATRIX_SIZE];
  int result[MATRIX_SIZE][MATRIX_SIZE];

  // Initialize matrices with random numbers
  srand(time(NULL));
  for (i = 0; i < MATRIX_SIZE; i++) {
    for (j = 0; j < MATRIX_SIZE; j++) {
      matrix1[i][j] = rand() % 10;
      matrix2[i][j] = rand() % 10;
    }
  }

  // Display matrices
  printf("Matrix 1:\n");
  for (i = 0; i < MATRIX_SIZE; i++) {
    for (j = 0; j < MATRIX_SIZE; j++) {
      printf("%3d ", matrix1[i][j]);
    }
    printf("\n");
  }

  printf("Matrix 2:\n");
  for (i = 0; i < MATRIX_SIZE; i++) {
    for (j = 0; j < MATRIX_SIZE; j++) {
      printf("%3d ", matrix2[i][j]);
    }
    printf("\n");
  }

  // Add matrices
  for (i = 0; i < MATRIX_SIZE; i++) {
    for (j = 0; j < MATRIX_SIZE; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }

  // Display result
  printf("Matrix 1 + Matrix 2:\n");
  for (i = 0; i < MATRIX_SIZE; i++) {
    for (j = 0; j < MATRIX_SIZE; j++) {
      printf("%3d ", result[i][j]);
    }
    printf("\n");
  }

  return 0;
}