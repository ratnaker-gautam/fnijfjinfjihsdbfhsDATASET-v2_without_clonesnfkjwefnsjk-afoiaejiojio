//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <complex.h>

#define M 5
#define N 7

// Complex matrix operations
void cmul(complex *A, complex *B, complex *C, int m, int n) {
  int i, j;
  for (i = 0; i < m; i++) {
    for (j = 0; j < n; j++) {
      C[i * n + j] = A[i * m + j] * B[j * m + i];
    }
  }
}

void cadd(complex *A, complex *B, complex *C, int m, int n) {
  int i, j;
  for (i = 0; i < m; i++) {
    for (j = 0; j < n; j++) {
      C[i * n + j] = A[i * m + j] + B[j * m + i];
    }
  }
}

void csub(complex *A, complex *B, complex *C, int m, int n) {
  int i, j;
  for (i = 0; i < m; i++) {
    for (j = 0; j < n; j++) {
      C[i * n + j] = A[i * m + j] - B[j * m + i];
    }
  }
}

void cdiv(complex *A, complex *B, complex *C, int m, int n) {
  int i, j;
  for (i = 0; i < m; i++) {
    for (j = 0; j < n; j++) {
      C[i * n + j] = A[i * m + j] / B[j * m + i];
    }
  }
}

int main() {
  complex A[M][N], B[M][N], C[M][N];
  int i, j;

  // Initialize matrices
  for (i = 0; i < M; i++) {
    for (j = 0; j < N; j++) {
      A[i][j] = (i + j) % 2 == 0 ? 1 + I : 1 - I;
      B[i][j] = (i + j) % 2 == 0 ? 1 - I : 1 + I;
      C[i][j] = 0;
    }
  }

  // Perform matrix operations
  cmul(A, B, C, M, N);
  cadd(A, B, C, M, N);
  csub(A, B, C, M, N);
  cdiv(A, B, C, M, N);

  // Print results
  for (i = 0; i < M; i++) {
    for (j = 0; j < N; j++) {
      printf("%.2f + %.2fi %.2f - %.2fi %.2f + %.2fi\n",
             creal(C[i][j]), cimag(C[i][j]),
             creal(A[i][j]), cimag(A[i][j]),
             creal(B[i][j]), cimag(B[i][j]));
    }
  }

  return 0;
}