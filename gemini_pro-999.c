//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: retro
/* Retro Matrix Operations Extravaganza */

#include <stdio.h>
#include <stdlib.h>

// Typedefs for matrix and vector structures
typedef int Matrix[4][4];
typedef int Vector[4];

// Function prototypes
void matrix_multiplication(Matrix A, Matrix B, Matrix C);
void vector_addition(Vector A, Vector B, Vector C);
void matrix_transpose(Matrix A, Matrix B);
void matrix_inverse(Matrix A, Matrix B);
void matrix_determinant(Matrix A, float *det);
void matrix_print(Matrix A);
void vector_print(Vector A);

// Main function
int main() {
  // Initialize matrices and vectors
  Matrix A = { {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16} };
  Matrix B = { {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1} };
  Matrix C;
  Vector v1 = {1, 2, 3, 4};
  Vector v2 = {5, 6, 7, 8};
  Vector v3;
  float det;

  // Perform matrix operations
  matrix_multiplication(A, B, C);
  vector_addition(v1, v2, v3);
  matrix_transpose(A, C);
  matrix_inverse(A, B);
  matrix_determinant(A, &det);

  // Print results
  printf("Matrix A:\n");
  matrix_print(A);
  printf("Matrix B:\n");
  matrix_print(B);
  printf("Matrix C (A * B):\n");
  matrix_print(C);
  printf("Vector v1:\n");
  vector_print(v1);
  printf("Vector v2:\n");
  vector_print(v2);
  printf("Vector v3 (v1 + v2):\n");
  vector_print(v3);
  printf("Transpose of A:\n");
  matrix_print(C);
  printf("Inverse of A:\n");
  matrix_print(B);
  printf("Determinant of A: %f\n", det);

  return 0;
}

// Matrix multiplication function
void matrix_multiplication(Matrix A, Matrix B, Matrix C) {
  for(int i = 0; i < 4; i++) {
    for(int j = 0; j < 4; j++) {
      C[i][j] = 0;
      for(int k = 0; k < 4; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }
}

// Vector addition function
void vector_addition(Vector A, Vector B, Vector C) {
  for(int i = 0; i < 4; i++) {
    C[i] = A[i] + B[i];
  }
}

// Matrix transpose function
void matrix_transpose(Matrix A, Matrix B) {
  for(int i = 0; i < 4; i++) {
    for(int j = 0; j < 4; j++) {
      B[i][j] = A[j][i];
    }
  }
}

// Matrix inverse function
void matrix_inverse(Matrix A, Matrix B) {
  float det;
  matrix_determinant(A, &det);
  if(det == 0) {
    printf("Error: Matrix is not invertible.\n");
    return;
  }
  for(int i = 0; i < 4; i++) {
    for(int j = 0; j < 4; j++) {
      B[i][j] = (A[j][i] / det);
    }
  }
}

// Matrix determinant function
void matrix_determinant(Matrix A, float *det) {
  *det = A[0][0] * (A[1][1] * A[2][2] - A[1][2] * A[2][1]) -
         A[0][1] * (A[1][0] * A[2][2] - A[1][2] * A[2][0]) +
         A[0][2] * (A[1][0] * A[2][1] - A[1][1] * A[2][0]);
}

// Matrix print function
void matrix_print(Matrix A) {
  for(int i = 0; i < 4; i++) {
    for(int j = 0; j < 4; j++) {
      printf("%d ", A[i][j]);
    }
    printf("\n");
  }
}

// Vector print function
void vector_print(Vector A) {
  for(int i = 0; i < 4; i++) {
    printf("%d ", A[i]);
  }
  printf("\n");
}