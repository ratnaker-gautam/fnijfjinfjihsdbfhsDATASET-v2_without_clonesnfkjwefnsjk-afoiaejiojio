//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Initialize a matrix with random values
void init_matrix(int matrix[ROWS][COLS]) {
  srand(time(NULL));
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix[i][j] = rand() % 100;
    }
  }
}

// Print a matrix
void print_matrix(int matrix[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Add two matrices
void add_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS], int result[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }
}

// Subtract two matrices
void subtract_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS], int result[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[i][j] = matrix1[i][j] - matrix2[i][j];
    }
  }
}

// Multiply two matrices
void multiply_matrices(int matrix1[ROWS][COLS], int matrix2[ROWS][COLS], int result[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[i][j] = 0;
      for (int k = 0; k < ROWS; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }
}

// Transpose a matrix
void transpose_matrix(int matrix[ROWS][COLS], int result[COLS][ROWS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[j][i] = matrix[i][j];
    }
  }
}

// Invert a matrix (if possible)
int invert_matrix(int matrix[ROWS][COLS], int result[ROWS][COLS]) {
  // Check if the matrix is invertible
  int determinant = 0;
  for (int i = 0; i < ROWS; i++) {
    determinant += matrix[i][i];
  }
  if (determinant == 0) {
    return 0;
  }

  // Invert the matrix using the adjoint matrix
  int adjoint[ROWS][COLS];
  transpose_matrix(matrix, adjoint);
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      adjoint[i][j] *= -1;
    }
  }

  // Calculate the inverse matrix
  multiply_matrices(adjoint, matrix, result);
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      result[i][j] /= determinant;
    }
  }

  return 1;
}

int main() {
  int matrix1[ROWS][COLS];
  int matrix2[ROWS][COLS];
  int result[ROWS][COLS];

  // Initialize the matrices with random values
  init_matrix(matrix1);
  init_matrix(matrix2);

  // Print the original matrices
  printf("Matrix 1:\n");
  print_matrix(matrix1);
  printf("Matrix 2:\n");
  print_matrix(matrix2);

  // Add the matrices
  add_matrices(matrix1, matrix2, result);
  printf("Sum of matrices:\n");
  print_matrix(result);

  // Subtract the matrices
  subtract_matrices(matrix1, matrix2, result);
  printf("Difference of matrices:\n");
  print_matrix(result);

  // Multiply the matrices
  multiply_matrices(matrix1, matrix2, result);
  printf("Product of matrices:\n");
  print_matrix(result);

  // Transpose the first matrix
  int transposed[COLS][ROWS];
  transpose_matrix(matrix1, transposed);
  printf("Transpose of Matrix 1:\n");
  print_matrix(transposed);

  // Invert the second matrix (if possible)
  int inverted[ROWS][COLS];
  int success = invert_matrix(matrix2, inverted);
  if (success) {
    printf("Inverse of Matrix 2:\n");
    print_matrix(inverted);
  } else {
    printf("Matrix 2 cannot be inverted.\n");
  }

  return 0;
}