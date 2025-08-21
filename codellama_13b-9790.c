//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: enthusiastic
// Enthusiastic Matrix Operations Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Matrix size

int main() {
  int A[N][N], B[N][N], C[N][N];

  // Initialize random seed
  srand(time(NULL));

  // Generate random matrices A and B
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      A[i][j] = rand() % 10;
      B[i][j] = rand() % 10;
    }
  }

  // Print matrices A and B
  printf("Matrix A:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", A[i][j]);
    }
    printf("\n");
  }
  printf("Matrix B:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", B[i][j]);
    }
    printf("\n");
  }

  // Perform matrix multiplication
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = 0;
      for (int k = 0; k < N; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }

  // Print matrix C
  printf("Matrix C:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", C[i][j]);
    }
    printf("\n");
  }

  return 0;
}