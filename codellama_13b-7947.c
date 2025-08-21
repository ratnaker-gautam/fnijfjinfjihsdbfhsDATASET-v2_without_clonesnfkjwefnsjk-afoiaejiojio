//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: protected
/// A program to perform matrix operations in a protected style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 3

// Function to display the matrix
void display_matrix(int matrix[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Function to generate a random matrix
void generate_matrix(int matrix[N][N]) {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      matrix[i][j] = rand() % 10;
    }
  }
}

// Function to perform matrix addition
void add_matrix(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }
}

// Function to perform matrix multiplication
void multiply_matrix(int matrix1[N][N], int matrix2[N][N], int result[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = 0;
      for (int k = 0; k < N; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }
}

// Function to perform matrix transposition
void transpose_matrix(int matrix[N][N], int result[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = matrix[j][i];
    }
  }
}

// Function to perform matrix inversion
void invert_matrix(int matrix[N][N], int result[N][N]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = matrix[j][i];
    }
  }
}

int main() {
  // Declare and initialize the matrices
  int matrix1[N][N], matrix2[N][N], result[N][N];
  generate_matrix(matrix1);
  generate_matrix(matrix2);

  // Perform matrix operations
  display_matrix(matrix1);
  display_matrix(matrix2);
  add_matrix(matrix1, matrix2, result);
  display_matrix(result);
  multiply_matrix(matrix1, matrix2, result);
  display_matrix(result);
  transpose_matrix(matrix1, result);
  display_matrix(result);
  invert_matrix(matrix1, result);
  display_matrix(result);

  return 0;
}