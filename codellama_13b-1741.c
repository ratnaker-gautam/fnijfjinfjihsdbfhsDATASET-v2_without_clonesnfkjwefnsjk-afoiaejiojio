//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 10

// Function to generate a random matrix
void generate_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      matrix[i][j] = rand() % 100;
    }
  }
}

// Function to print a matrix
void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// Function to transpose a matrix
void transpose(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
  int temp;
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = i + 1; j < MATRIX_SIZE; j++) {
      temp = matrix[i][j];
      matrix[i][j] = matrix[j][i];
      matrix[j][i] = temp;
    }
  }
}

// Function to multiply two matrices
void multiply(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      result[i][j] = 0;
      for (int k = 0; k < MATRIX_SIZE; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }
}

int main() {
  srand(time(NULL));

  // Generate two random matrices
  int matrix1[MATRIX_SIZE][MATRIX_SIZE], matrix2[MATRIX_SIZE][MATRIX_SIZE];
  generate_matrix(matrix1);
  generate_matrix(matrix2);

  // Print the matrices
  printf("Matrix 1:\n");
  print_matrix(matrix1);
  printf("Matrix 2:\n");
  print_matrix(matrix2);

  // Transpose matrix 1
  transpose(matrix1);
  printf("Transposed Matrix 1:\n");
  print_matrix(matrix1);

  // Multiply matrix 1 and matrix 2
  int result[MATRIX_SIZE][MATRIX_SIZE];
  multiply(matrix1, matrix2, result);
  printf("Result:\n");
  print_matrix(result);

  return 0;
}