//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M 3
#define N 4

// Matrix addition
void matrix_add(double A[M][N], double B[M][N], double C[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = A[i][j] + B[i][j];
    }
  }
}

// Matrix subtraction
void matrix_sub(double A[M][N], double B[M][N], double C[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = A[i][j] - B[i][j];
    }
  }
}

// Matrix multiplication
void matrix_mul(double A[M][N], double B[N][M], double C[M][M]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < M; j++) {
      C[i][j] = 0;
      for (int k = 0; k < N; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }
}

// Matrix transpose
void matrix_transpose(double A[M][N], double C[N][M]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      C[j][i] = A[i][j];
    }
  }
}

// Matrix inverse using Gaussian elimination
int matrix_inverse(double A[M][N], double C[N][M]) {
  // Create an augmented matrix [A | I]
  double AI[M][2 * N];
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      AI[i][j] = A[i][j];
    }
    for (int j = N; j < 2 * N; j++) {
      AI[i][j] = (i == j - N) ? 1 : 0;
    }
  }

  // Perform Gaussian elimination
  for (int i = 0; i < M; i++) {
    // Normalize the ith row
    double factor = AI[i][i];
    if (factor == 0) {
      return 0;  // Matrix is not invertible
    }
    for (int j = 0; j < 2 * N; j++) {
      AI[i][j] /= factor;
    }

    // Subtract ith row from other rows
    for (int j = i + 1; j < M; j++) {
      double factor = AI[j][i];
      for (int k = 0; k < 2 * N; k++) {
        AI[j][k] -= factor * AI[i][k];
      }
    }
  }

  // Extract the inverse matrix from the augmented matrix
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = AI[i][j + N];
    }
  }

  return 1;
}

// Matrix determinant using Gaussian elimination
double matrix_det(double A[M][N]) {
  // Create an augmented matrix [A | I]
  double AI[M][2 * N];
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      AI[i][j] = A[i][j];
    }
    for (int j = N; j < 2 * N; j++) {
      AI[i][j] = (i == j - N) ? 1 : 0;
    }
  }

  // Perform Gaussian elimination
  for (int i = 0; i < M; i++) {
    // Normalize the ith row
    double factor = AI[i][i];
    if (factor == 0) {
      return 0;  // Matrix is not invertible
    }
    for (int j = 0; j < 2 * N; j++) {
      AI[i][j] /= factor;
    }

    // Subtract ith row from other rows
    for (int j = i + 1; j < M; j++) {
      double factor = AI[j][i];
      for (int k = 0; k < 2 * N; k++) {
        AI[j][k] -= factor * AI[i][k];
      }
    }
  }

  // Calculate the determinant
  double det = 1;
  for (int i = 0; i < M; i++) {
    det *= AI[i][i];
  }

  return det;
}

// Main function
int main() {
  // Define two matrices
  double A[M][N] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
  };

  double B[M][N] = {
    {13, 14, 15, 16},
    {17, 18, 19, 20},
    {21, 22, 23, 24}
  };

  // Perform matrix operations
  double C[M][N];
  matrix_add(A, B, C);
  printf("Matrix addition:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%f ", C[i][j]);
    }
    printf("\n");
  }

  matrix_sub(A, B, C);
  printf("Matrix subtraction:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%f ", C[i][j]);
    }
    printf("\n");
  }

  // (Assumes B is square and nonsingular)
  double D[M][M];
  matrix_mul(A, B, D);
  printf("Matrix multiplication:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < M; j++) {
      printf("%f ", D[i][j]);
    }
    printf("\n");
  }

  double E[N][M];
  matrix_transpose(A, E);
  printf("Matrix transpose:\n");
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      printf("%f ", E[i][j]);
    }
    printf("\n");
  }

  // (Assumes A is square and nonsingular)
  double F[N][M];
  if (matrix_inverse(A, F)) {
    printf("Matrix inverse:\n");
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < M; j++) {
        printf("%f ", F[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("Matrix is not invertible.\n");
  }

  double det = matrix_det(A);
  printf("Matrix determinant: %f\n", det);

  return 0;
}