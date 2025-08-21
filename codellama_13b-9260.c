//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: real-life
/*
 * Matrix Operations Example Program
 *
 * This program demonstrates basic matrix operations in C,
 * including matrix addition, subtraction, multiplication,
 * and transposition.
 */

#include <stdio.h>

// Define a struct to represent a matrix
typedef struct {
  int rows;
  int cols;
  int **data;
} Matrix;

// Function to create a matrix
Matrix* createMatrix(int rows, int cols) {
  Matrix *matrix = malloc(sizeof(Matrix));
  matrix->rows = rows;
  matrix->cols = cols;
  matrix->data = malloc(rows * sizeof(int*));
  for (int i = 0; i < rows; i++) {
    matrix->data[i] = malloc(cols * sizeof(int));
  }
  return matrix;
}

// Function to print a matrix
void printMatrix(Matrix *matrix) {
  for (int i = 0; i < matrix->rows; i++) {
    for (int j = 0; j < matrix->cols; j++) {
      printf("%d ", matrix->data[i][j]);
    }
    printf("\n");
  }
}

// Function to add two matrices
Matrix* addMatrices(Matrix *matrix1, Matrix *matrix2) {
  Matrix *result = createMatrix(matrix1->rows, matrix1->cols);
  for (int i = 0; i < matrix1->rows; i++) {
    for (int j = 0; j < matrix1->cols; j++) {
      result->data[i][j] = matrix1->data[i][j] + matrix2->data[i][j];
    }
  }
  return result;
}

// Function to subtract two matrices
Matrix* subtractMatrices(Matrix *matrix1, Matrix *matrix2) {
  Matrix *result = createMatrix(matrix1->rows, matrix1->cols);
  for (int i = 0; i < matrix1->rows; i++) {
    for (int j = 0; j < matrix1->cols; j++) {
      result->data[i][j] = matrix1->data[i][j] - matrix2->data[i][j];
    }
  }
  return result;
}

// Function to multiply two matrices
Matrix* multiplyMatrices(Matrix *matrix1, Matrix *matrix2) {
  Matrix *result = createMatrix(matrix1->rows, matrix2->cols);
  for (int i = 0; i < matrix1->rows; i++) {
    for (int j = 0; j < matrix2->cols; j++) {
      result->data[i][j] = 0;
      for (int k = 0; k < matrix1->cols; k++) {
        result->data[i][j] += matrix1->data[i][k] * matrix2->data[k][j];
      }
    }
  }
  return result;
}

// Function to transpose a matrix
Matrix* transposeMatrix(Matrix *matrix) {
  Matrix *result = createMatrix(matrix->cols, matrix->rows);
  for (int i = 0; i < matrix->rows; i++) {
    for (int j = 0; j < matrix->cols; j++) {
      result->data[j][i] = matrix->data[i][j];
    }
  }
  return result;
}

int main() {
  // Create two matrices
  Matrix *matrix1 = createMatrix(2, 2);
  Matrix *matrix2 = createMatrix(2, 2);

  // Initialize matrix1 with values
  matrix1->data[0][0] = 1;
  matrix1->data[0][1] = 2;
  matrix1->data[1][0] = 3;
  matrix1->data[1][1] = 4;

  // Initialize matrix2 with values
  matrix2->data[0][0] = 5;
  matrix2->data[0][1] = 6;
  matrix2->data[1][0] = 7;
  matrix2->data[1][1] = 8;

  // Add matrices
  Matrix *result1 = addMatrices(matrix1, matrix2);
  printf("Matrix 1 + Matrix 2 = \n");
  printMatrix(result1);

  // Subtract matrices
  Matrix *result2 = subtractMatrices(matrix1, matrix2);
  printf("Matrix 1 - Matrix 2 = \n");
  printMatrix(result2);

  // Multiply matrices
  Matrix *result3 = multiplyMatrices(matrix1, matrix2);
  printf("Matrix 1 * Matrix 2 = \n");
  printMatrix(result3);

  // Transpose matrix1
  Matrix *result4 = transposeMatrix(matrix1);
  printf("Transpose of Matrix 1 = \n");
  printMatrix(result4);

  // Free memory
  freeMatrix(matrix1);
  freeMatrix(matrix2);
  freeMatrix(result1);
  freeMatrix(result2);
  freeMatrix(result3);
  freeMatrix(result4);

  return 0;
}

void freeMatrix(Matrix *matrix) {
  for (int i = 0; i < matrix->rows; i++) {
    free(matrix->data[i]);
  }
  free(matrix->data);
  free(matrix);
}