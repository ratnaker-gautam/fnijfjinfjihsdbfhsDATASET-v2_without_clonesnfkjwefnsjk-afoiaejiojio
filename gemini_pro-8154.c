//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the size of the matrices
#define MATRIX_SIZE 5

// Function to initialize a matrix with random values
void initialize_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      matrix[i][j] = rand() % 10;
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

// Function to add two matrices
void add_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }
}

// Function to subtract two matrices
void subtract_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      result[i][j] = matrix1[i][j] - matrix2[i][j];
    }
  }
}

// Function to multiply two matrices
void multiply_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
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
  // Initialize the matrices
  int matrix1[MATRIX_SIZE][MATRIX_SIZE];
  int matrix2[MATRIX_SIZE][MATRIX_SIZE];
  int result[MATRIX_SIZE][MATRIX_SIZE];

  printf("Initializing matrices...\n");
  initialize_matrix(matrix1);
  initialize_matrix(matrix2);

  printf("Printing matrices...\n");
  printf("Matrix 1:\n");
  print_matrix(matrix1);
  printf("Matrix 2:\n");
  print_matrix(matrix2);

  printf("Adding matrices...\n");
  add_matrices(matrix1, matrix2, result);
  printf("Result:\n");
  print_matrix(result);

  printf("Subtracting matrices...\n");
  subtract_matrices(matrix1, matrix2, result);
  printf("Result:\n");
  print_matrix(result);

  printf("Multiplying matrices...\n");
  multiply_matrices(matrix1, matrix2, result);
  printf("Result:\n");
  print_matrix(result);

  return 0;
}