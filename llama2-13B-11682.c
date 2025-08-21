//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MATRIX_ROCKS 1

// Matrix operations! 💥

// Define a function to print a matrix
void print_matrix(int mat[10][10]) {
  int i, j;
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      printf("%3d ", mat[i][j]);
    }
    printf("\n");
  }
}

// Define a function to add two matrices
void add_matrices(int mat1[10][10], int mat2[10][10], int result[10][10]) {
  int i, j;
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      result[i][j] = mat1[i][j] + mat2[i][j];
    }
  }
}

// Define a function to multiply a matrix by a scalar
void scale_matrix(int mat[10][10], int scalar) {
  int i, j;
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      mat[i][j] *= scalar;
    }
  }
}

// Define a function to transpose a matrix
void transpose_matrix(int mat[10][10], int result[10][10]) {
  int i, j, k;
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      for (k = 0; k < 10; k++) {
        result[i][k] += mat[k][j] * mat[i][k];
      }
    }
  }
}

int main() {
  int mat1[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
                      {2, 4, 6, 8, 10, 12, 14, 16, 18, 20},
                      {3, 6, 9, 12, 15, 18, 21, 24, 27, 30},
                      {4, 8, 12, 16, 20, 24, 28, 32, 36, 40},
                      {5, 10, 15, 20, 25, 30, 35, 40, 45, 50},
                      {6, 12, 18, 24, 30, 36, 42, 48, 54, 60},
                      {7, 14, 21, 28, 35, 42, 49, 56, 63, 70},
                      {8, 16, 24, 32, 40, 48, 56, 64, 72, 80},
                      {9, 18, 27, 36, 45, 54, 63, 72, 81, 90},
                      {10, 20, 30, 40, 50, 60, 70, 80, 90, 100}};
  int mat2[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
                      {2, 4, 6, 8, 10, 12, 14, 16, 18, 20},
                      {3, 6, 9, 12, 15, 18, 21, 24, 27, 30},
                      {4, 8, 12, 16, 20, 24, 28, 32, 36, 40},
                      {5, 10, 15, 20, 25, 30, 35, 40, 45, 50},
                      {6, 12, 18, 24, 30, 36, 42, 48, 54, 60},
                      {7, 14, 21, 28, 35, 42, 49, 56, 63, 70},
                      {8, 16, 24, 32, 40, 48, 56, 64, 72, 80},
                      {9, 18, 27, 36, 45, 54, 63, 72, 81, 90},
                      {10, 20, 30, 40, 50, 60, 70, 80, 90, 100}};
  int result[10][10];

  // Matrix operations! 💥
  add_matrices(mat1, mat2, result);
  scale_matrix(mat1, 2);
  transpose_matrix(mat1, result);

  // Print the result 📝
  print_matrix(result);

  return 0;
}