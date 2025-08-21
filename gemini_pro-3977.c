//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Define the maximum size of the matrix
#define MAX_SIZE 10

// Define the data type for the matrix
typedef int matrix[MAX_SIZE][MAX_SIZE];

// Define the function to print the matrix
void print_matrix(matrix m, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d ", m[i][j]);
    }
    printf("\n");
  }
}

// Define the function to add two matrices
void add_matrices(matrix m1, matrix m2, matrix result, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      result[i][j] = m1[i][j] + m2[i][j];
    }
  }
}

// Define the function to subtract two matrices
void subtract_matrices(matrix m1, matrix m2, matrix result, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      result[i][j] = m1[i][j] - m2[i][j];
    }
  }
}

// Define the function to multiply two matrices
void multiply_matrices(matrix m1, matrix m2, matrix result, int rows1, int cols1, int rows2, int cols2) {
  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols2; j++) {
      result[i][j] = 0;
      for (int k = 0; k < cols1; k++) {
        result[i][j] += m1[i][k] * m2[k][j];
      }
    }
  }
}

// Define the function to find the transpose of a matrix
void transpose_matrix(matrix m, matrix result, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      result[j][i] = m[i][j];
    }
  }
}

// Main function
int main() {
  // Declare the matrices
  matrix m1, m2, result;

  // Initialize the matrices
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      m1[i][j] = rand() % 10;
      m2[i][j] = rand() % 10;
    }
  }

  // Print the matrices
  printf("Matrix 1:\n");
  print_matrix(m1, MAX_SIZE, MAX_SIZE);

  printf("Matrix 2:\n");
  print_matrix(m2, MAX_SIZE, MAX_SIZE);

  // Add the matrices
  add_matrices(m1, m2, result, MAX_SIZE, MAX_SIZE);

  // Print the result
  printf("Result of addition:\n");
  print_matrix(result, MAX_SIZE, MAX_SIZE);

  // Subtract the matrices
  subtract_matrices(m1, m2, result, MAX_SIZE, MAX_SIZE);

  // Print the result
  printf("Result of subtraction:\n");
  print_matrix(result, MAX_SIZE, MAX_SIZE);

  // Multiply the matrices
  multiply_matrices(m1, m2, result, MAX_SIZE, MAX_SIZE, MAX_SIZE, MAX_SIZE);

  // Print the result
  printf("Result of multiplication:\n");
  print_matrix(result, MAX_SIZE, MAX_SIZE);

  // Find the transpose of the matrix
  transpose_matrix(m1, result, MAX_SIZE, MAX_SIZE);

  // Print the result
  printf("Result of transpose:\n");
  print_matrix(result, MAX_SIZE, MAX_SIZE);

  return 0;
}