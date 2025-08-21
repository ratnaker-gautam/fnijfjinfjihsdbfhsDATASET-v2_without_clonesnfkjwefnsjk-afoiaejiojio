//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Matrix dimensions
#define ROWS 10
#define COLUMNS 10

// Function to initialize a matrix with random values
void initialize_matrix(int matrix[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      matrix[i][j] = rand() % 100;
    }
  }
}

// Function to print a matrix
void print_matrix(int matrix[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Function to add two matrices
void add_matrices(int matrix1[ROWS][COLUMNS], int matrix2[ROWS][COLUMNS], int result[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }
}

// Function to subtract two matrices
void subtract_matrices(int matrix1[ROWS][COLUMNS], int matrix2[ROWS][COLUMNS], int result[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      result[i][j] = matrix1[i][j] - matrix2[i][j];
    }
  }
}

// Function to multiply two matrices
void multiply_matrices(int matrix1[ROWS][COLUMNS], int matrix2[COLUMNS][ROWS], int result[ROWS][COLUMNS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      result[i][j] = 0;
      for (int k = 0; k < COLUMNS; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }
}

// Function to find the determinant of a matrix
int determinant(int matrix[ROWS][COLUMNS]) {
  if (ROWS != COLUMNS) {
    return 0; // Determinant is undefined for non-square matrices
  }

  // Base case for a 1x1 matrix
  if (ROWS == 1) {
    return matrix[0][0];
  }

  int det = 0;
  for (int i = 0; i < ROWS; i++) {
    // Create a submatrix without the ith row and jth column
    int submatrix[ROWS - 1][COLUMNS - 1];
    for (int j = 0; j < ROWS; j++) {
      if (j == i) {
        continue;
      }
      for (int k = 1; k < ROWS; k++) {
        int col = j < i ? j : j - 1;
        submatrix[j - 1][k - 1] = matrix[j][k];
      }
    }

    // Recursively compute the determinant of the submatrix
    int submatrix_det = determinant(submatrix);

    // Add the result to the determinant with the appropriate sign
    if (i % 2 == 0) {
      det += matrix[i][0] * submatrix_det;
    } else {
      det -= matrix[i][0] * submatrix_det;
    }
  }

  return det;
}

// Function to find the inverse of a matrix
void inverse_matrix(int matrix[ROWS][COLUMNS], int inverse[ROWS][COLUMNS]) {
  if (ROWS != COLUMNS) {
    return; // Inverse is undefined for non-square matrices
  }

  // Calculate the determinant
  int det = determinant(matrix);

  // Check if the matrix is invertible
  if (det == 0) {
    return; // Matrix is not invertible
  }

  // Initialize the inverse matrix to the identity matrix
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLUMNS; j++) {
      inverse[i][j] = i == j ? 1 : 0;
    }
  }

  // Perform Gauss-Jordan elimination on the augmented matrix [matrix | inverse]
  for (int i = 0; i < ROWS; i++) {
    // Divide the ith row by the ith diagonal element
    int div = matrix[i][i];
    for (int j = 0; j < COLUMNS; j++) {
      matrix[i][j] /= div;
      inverse[i][j] /= div;
    }

    // Subtract multiples of the ith row from the other rows to create a zero row
    for (int j = 0; j < ROWS; j++) {
      if (i == j) {
        continue;
      }
      int mult = matrix[j][i];
      for (int k = 0; k < COLUMNS; k++) {
        matrix[j][k] -= mult * matrix[i][k];
        inverse[j][k] -= mult * inverse[i][k];
      }
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create three matrices
  int matrix1[ROWS][COLUMNS], matrix2[ROWS][COLUMNS], result[ROWS][COLUMNS];

  // Initialize the matrices with random values
  initialize_matrix(matrix1);
  initialize_matrix(matrix2);

  // Print the original matrices
  printf("Matrix 1:\n");
  print_matrix(matrix1);
  printf("\nMatrix 2:\n");
  print_matrix(matrix2);

  // Add the matrices
  add_matrices(matrix1, matrix2, result);

  // Print the result of the addition
  printf("\nResult of addition:\n");
  print_matrix(result);

  // Subtract the matrices
  subtract_matrices(matrix1, matrix2, result);

  // Print the result of the subtraction
  printf("\nResult of subtraction:\n");
  print_matrix(result);

  // Multiply the matrices
  multiply_matrices(matrix1, matrix2, result);

  // Print the result of the multiplication
  printf("\nResult of multiplication:\n");
  print_matrix(result);

  // Find the determinant of matrix1
  int det = determinant(matrix1);

  // Print the determinant
  printf("\nDeterminant of matrix1: %d\n", det);

  // Find the inverse of matrix1
  inverse_matrix(matrix1, result);

  // Print the inverse
  printf("\nInverse of matrix1:\n");
  print_matrix(result);

  return 0;
}