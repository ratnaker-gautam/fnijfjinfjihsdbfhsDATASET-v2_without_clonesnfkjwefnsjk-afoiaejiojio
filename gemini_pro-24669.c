//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the matrices
#define M 10
#define N 10

// Define the data type of the matrices
typedef int matrix[M][N];

// Function to initialize the matrices
void initialize_matrices(matrix a, matrix b) {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the matrices with random numbers
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      a[i][j] = rand() % 10;
      b[i][j] = rand() % 10;
    }
  }
}

// Function to print the matrices
void print_matrices(matrix a, matrix b, matrix c) {
  // Print the first matrix
  printf("Matrix A:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", a[i][j]);
    }
    printf("\n");
  }

  // Print the second matrix
  printf("Matrix B:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", b[i][j]);
    }
    printf("\n");
  }

  // Print the result matrix
  printf("Matrix C:\n");
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }
}

// Function to add the matrices
void add_matrices(matrix a, matrix b, matrix c) {
  // Add the corresponding elements of the matrices
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      c[i][j] = a[i][j] + b[i][j];
    }
  }
}

// Function to subtract the matrices
void subtract_matrices(matrix a, matrix b, matrix c) {
  // Subtract the corresponding elements of the matrices
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      c[i][j] = a[i][j] - b[i][j];
    }
  }
}

// Function to multiply the matrices
void multiply_matrices(matrix a, matrix b, matrix c) {
  // Multiply the corresponding elements of the matrices
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      c[i][j] = 0;
      for (int k = 0; k < N; k++) {
        c[i][j] += a[i][k] * b[k][j];
      }
    }
  }
}

// Main function
int main() {
  // Declare the matrices
  matrix a, b, c;

  // Initialize the matrices
  initialize_matrices(a, b);

  // Print the matrices
  print_matrices(a, b, c);

  // Add the matrices
  add_matrices(a, b, c);

  // Print the result matrix
  printf("Matrix A + Matrix B:\n");
  print_matrices(a, b, c);

  // Subtract the matrices
  subtract_matrices(a, b, c);

  // Print the result matrix
  printf("Matrix A - Matrix B:\n");
  print_matrices(a, b, c);

  // Multiply the matrices
  multiply_matrices(a, b, c);

  // Print the result matrix
  printf("Matrix A * Matrix B:\n");
  print_matrices(a, b, c);

  return 0;
}