//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: Claude Shannon
// Claude Shannon Matrix Operations Example Program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the matrix
#define N 4

// Define the matrix data type
typedef double matrix[N][N];

// Define the matrix operations
#define MATRIX_ADD(A, B, C) {\
  for (int i = 0; i < N; i++) {\
    for (int j = 0; j < N; j++) {\
      C[i][j] = A[i][j] + B[i][j];\
    }\
  }\
}

#define MATRIX_SUB(A, B, C) {\
  for (int i = 0; i < N; i++) {\
    for (int j = 0; j < N; j++) {\
      C[i][j] = A[i][j] - B[i][j];\
    }\
  }\
}

#define MATRIX_MUL(A, B, C) {\
  for (int i = 0; i < N; i++) {\
    for (int j = 0; j < N; j++) {\
      C[i][j] = 0;\
      for (int k = 0; k < N; k++) {\
        C[i][j] += A[i][k] * B[k][j];\
      }\
    }\
  }\
}

#define MATRIX_TRANSPOSE(A, B) {\
  for (int i = 0; i < N; i++) {\
    for (int j = 0; j < N; j++) {\
      B[i][j] = A[j][i];\
    }\
  }\
}

// Define the main function
int main() {
  // Declare two matrices
  matrix A = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
  matrix B = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};

  // Declare a result matrix
  matrix C;

  // Perform matrix addition
  MATRIX_ADD(A, B, C);

  // Print the result
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%lf ", C[i][j]);
    }
    printf("\n");
  }

  // Perform matrix subtraction
  MATRIX_SUB(A, B, C);

  // Print the result
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%lf ", C[i][j]);
    }
    printf("\n");
  }

  // Perform matrix multiplication
  MATRIX_MUL(A, B, C);

  // Print the result
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%lf ", C[i][j]);
    }
    printf("\n");
  }

  // Perform matrix transpose
  MATRIX_TRANSPOSE(A, B);

  // Print the result
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%lf ", B[i][j]);
    }
    printf("\n");
  }

  return 0;
}