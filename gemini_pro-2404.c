//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

typedef int matrix_t[10][10];

int main() {
  // Create two matrices
  matrix_t a, b;

  // Initialize the matrices
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      a[i][j] = rand() % 10;
      b[i][j] = rand() % 10;
    }
  }

  // Print the matrices
  printf("Matrix a:\n");
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", a[i][j]);
    }
    printf("\n");
  }

  printf("Matrix b:\n");
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", b[i][j]);
    }
    printf("\n");
  }

  // Add the matrices
  matrix_t c;
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      c[i][j] = a[i][j] + b[i][j];
    }
  }

  // Print the sum of the matrices
  printf("Sum of matrices a and b:\n");
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  return 0;
}