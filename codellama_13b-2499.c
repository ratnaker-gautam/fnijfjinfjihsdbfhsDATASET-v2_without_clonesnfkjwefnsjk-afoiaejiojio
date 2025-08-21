//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: automated
// Matrix Operations Example Program

#include <stdio.h>
#include <stdlib.h>

#define N 3

int main() {
  // Declare two matrices
  int a[N][N], b[N][N];

  // Initialize matrices with random values
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      a[i][j] = rand() % 10;
      b[i][j] = rand() % 10;
    }
  }

  // Print matrices
  printf("Matrix A:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", a[i][j]);
    }
    printf("\n");
  }

  printf("Matrix B:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", b[i][j]);
    }
    printf("\n");
  }

  // Add matrices
  int c[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      c[i][j] = a[i][j] + b[i][j];
    }
  }

  // Print sum matrix
  printf("Sum of matrices:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  // Subtract matrices
  int d[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      d[i][j] = a[i][j] - b[i][j];
    }
  }

  // Print difference matrix
  printf("Difference of matrices:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", d[i][j]);
    }
    printf("\n");
  }

  return 0;
}