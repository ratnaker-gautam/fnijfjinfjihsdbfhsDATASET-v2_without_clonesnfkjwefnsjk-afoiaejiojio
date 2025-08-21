//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define the size of the matrices
#define N 3

// Declare the matrices
int A[N][N], B[N][N], C[N][N];

// Function to initialize the matrices
void initialize_matrices() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      A[i][j] = rand() % 10;
      B[i][j] = rand() % 10;
    }
  }
}

// Function to print the matrix
void print_matrix(int matrix[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Function to add two matrices
void add_matrices() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = A[i][j] + B[i][j];
    }
  }
}

// Function to subtract two matrices
void subtract_matrices() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = A[i][j] - B[i][j];
    }
  }
}

// Function to multiply two matrices
void multiply_matrices() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      C[i][j] = 0;
      for (int k = 0; k < N; k++) {
        C[i][j] += A[i][k] * B[k][j];
      }
    }
  }
}

int main() {
  // Initialize the matrices
  initialize_matrices();

  // Print the original matrices
  printf("Matrix A:\n");
  print_matrix(A);
  printf("\nMatrix B:\n");
  print_matrix(B);

  // Add the matrices
  add_matrices();

  // Print the result
  printf("\nMatrix A + Matrix B:\n");
  print_matrix(C);

  // Subtract the matrices
  subtract_matrices();

  // Print the result
  printf("\nMatrix A - Matrix B:\n");
  print_matrix(C);

  // Multiply the matrices
  multiply_matrices();

  // Print the result
  printf("\nMatrix A * Matrix B:\n");
  print_matrix(C);

  return 0;
}