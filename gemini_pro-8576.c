//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

// Initialize a matrix with random values
void init_matrix(int matrix[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix[i][j] = rand() % 10;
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
void transpose_matrix(int matrix[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = i + 1; j < COLS; j++) {
      int temp = matrix[i][j];
      matrix[i][j] = matrix[j][i];
      matrix[j][i] = temp;
    }
  }
}

int main() {
  // Initialize two matrices with random values
  int matrix1[ROWS][COLS], matrix2[ROWS][COLS];
  init_matrix(matrix1);
  init_matrix(matrix2);

  // Print the original matrices
  printf("Matrix 1:\n");
  print_matrix(matrix1);
  printf("Matrix 2:\n");
  print_matrix(matrix2);

  // Add the two matrices
  int result1[ROWS][COLS];
  add_matrices(matrix1, matrix2, result1);

  // Print the result of the addition
  printf("Result of addition:\n");
  print_matrix(result1);

  // Subtract the two matrices
  int result2[ROWS][COLS];
  subtract_matrices(matrix1, matrix2, result2);

  // Print the result of the subtraction
  printf("Result of subtraction:\n");
  print_matrix(result2);

  // Multiply the two matrices
  int result3[ROWS][COLS];
  multiply_matrices(matrix1, matrix2, result3);

  // Print the result of the multiplication
  printf("Result of multiplication:\n");
  print_matrix(result3);

  // Transpose the first matrix
  transpose_matrix(matrix1);

  // Print the transposed matrix
  printf("Transposed matrix:\n");
  print_matrix(matrix1);

  return 0;
}