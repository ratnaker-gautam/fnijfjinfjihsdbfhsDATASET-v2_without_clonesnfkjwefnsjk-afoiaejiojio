//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: multivariable
/*
 * A unique C Matrix operations example program in a multivariable style
 */

#include <stdio.h>
#include <stdlib.h>

// Function to add two matrices
void add_matrices(int m1[3][3], int m2[3][3], int result[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result[i][j] = m1[i][j] + m2[i][j];
    }
  }
}

// Function to subtract two matrices
void subtract_matrices(int m1[3][3], int m2[3][3], int result[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result[i][j] = m1[i][j] - m2[i][j];
    }
  }
}

// Function to multiply two matrices
void multiply_matrices(int m1[3][3], int m2[3][3], int result[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result[i][j] = 0;
      for (int k = 0; k < 3; k++) {
        result[i][j] += m1[i][k] * m2[k][j];
      }
    }
  }
}

// Function to transpose a matrix
void transpose_matrix(int m[3][3], int result[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      result[i][j] = m[j][i];
    }
  }
}

// Function to print a matrix
void print_matrix(int m[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", m[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int m1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int m2[3][3] = {{10, 11, 12}, {13, 14, 15}, {16, 17, 18}};
  int result[3][3];

  // Add two matrices
  add_matrices(m1, m2, result);
  printf("Addition of matrices:\n");
  print_matrix(result);

  // Subtract two matrices
  subtract_matrices(m1, m2, result);
  printf("Subtraction of matrices:\n");
  print_matrix(result);

  // Multiply two matrices
  multiply_matrices(m1, m2, result);
  printf("Multiplication of matrices:\n");
  print_matrix(result);

  // Transpose a matrix
  transpose_matrix(m1, result);
  printf("Transpose of matrix:\n");
  print_matrix(result);

  return 0;
}