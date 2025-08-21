//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: excited
// A unique C Matrix operations example program in an excited style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 5 // rows
#define N 5 // columns

// function to generate a random matrix
void generate_matrix(int matrix[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      matrix[i][j] = rand() % 10;
    }
  }
}

// function to display a matrix
void display_matrix(int matrix[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

// function to transpose a matrix
void transpose_matrix(int matrix[M][N]) {
  int temp;
  for (int i = 0; i < M; i++) {
    for (int j = i + 1; j < N; j++) {
      temp = matrix[i][j];
      matrix[i][j] = matrix[j][i];
      matrix[j][i] = temp;
    }
  }
}

// function to multiply two matrices
void multiply_matrices(int matrix1[M][N], int matrix2[M][N], int result[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = 0;
      for (int k = 0; k < N; k++) {
        result[i][j] += matrix1[i][k] * matrix2[k][j];
      }
    }
  }
}

// function to add two matrices
void add_matrices(int matrix1[M][N], int matrix2[M][N], int result[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = matrix1[i][j] + matrix2[i][j];
    }
  }
}

// function to subtract two matrices
void subtract_matrices(int matrix1[M][N], int matrix2[M][N], int result[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      result[i][j] = matrix1[i][j] - matrix2[i][j];
    }
  }
}

// main function
int main() {
  srand(time(0));

  int matrix1[M][N], matrix2[M][N], result[M][N];

  generate_matrix(matrix1);
  generate_matrix(matrix2);

  printf("Matrix 1:\n");
  display_matrix(matrix1);

  printf("Matrix 2:\n");
  display_matrix(matrix2);

  transpose_matrix(matrix1);
  printf("Transpose of Matrix 1:\n");
  display_matrix(matrix1);

  multiply_matrices(matrix1, matrix2, result);
  printf("Product of Matrix 1 and Matrix 2:\n");
  display_matrix(result);

  add_matrices(matrix1, matrix2, result);
  printf("Sum of Matrix 1 and Matrix 2:\n");
  display_matrix(result);

  subtract_matrices(matrix1, matrix2, result);
  printf("Difference of Matrix 1 and Matrix 2:\n");
  display_matrix(result);

  return 0;
}