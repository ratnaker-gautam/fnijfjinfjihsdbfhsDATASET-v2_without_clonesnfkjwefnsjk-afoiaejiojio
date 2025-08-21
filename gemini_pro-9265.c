//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Define a macro to swap two values
#define SWAP(a, b) { int temp = a; a = b; b = temp; }

// Define a macro to print a matrix
#define PRINT_MATRIX(matrix, rows, cols) \
  for (int i = 0; i < rows; i++) { \
    for (int j = 0; j < cols; j++) { \
      printf("%d ", matrix[i][j]); \
    } \
    printf("\n"); \
  }

// Define a function to transpose a matrix
void transpose(int matrix[][100], int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = i + 1; j < cols; j++) {
      SWAP(matrix[i][j], matrix[j][i]);
    }
  }
}

// Define a function to multiply two matrices
void multiply(int matrix1[][100], int matrix2[][100], int rows1, int cols1, int rows2, int cols2) {
  int result[100][100] = {0};

  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols2; j++) {
      for (int k = 0; k < cols1; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }

  // Print the result matrix
  PRINT_MATRIX(result, rows1, cols2);
}

int main() {
  // Define the first matrix
  int matrix1[100][100] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
  };

  // Define the second matrix
  int matrix2[100][100] = {
    {10, 11, 12},
    {13, 14, 15},
    {16, 17, 18}
  };

  // Get the dimensions of the first matrix
  int rows1 = sizeof(matrix1) / sizeof(matrix1[0]);
  int cols1 = sizeof(matrix1[0]) / sizeof(int);

  // Get the dimensions of the second matrix
  int rows2 = sizeof(matrix2) / sizeof(matrix2[0]);
  int cols2 = sizeof(matrix2[0]) / sizeof(int);

  // Check if the matrices can be multiplied
  if (cols1 != rows2) {
    printf("The matrices cannot be multiplied.\n");
    return 1;
  }

  // Transpose the second matrix
  transpose(matrix2, rows2, cols2);

  // Multiply the two matrices
  multiply(matrix1, matrix2, rows1, cols1, rows2, cols2);

  return 0;
}