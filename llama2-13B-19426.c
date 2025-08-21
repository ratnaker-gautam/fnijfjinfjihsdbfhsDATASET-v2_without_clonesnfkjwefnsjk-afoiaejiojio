//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the matrix operations
void matrix_multiply(int **a, int **b, int **c) {
  int i, j, k;
  for(i = 0; i < 3; i++) {
    for(j = 0; j < 3; j++) {
      for(k = 0; k < 3; k++) {
        c[i][j] += a[i][k] * b[k][j];
      }
    }
  }
}

void matrix_add(int **a, int **b, int **c) {
  int i, j, k;
  for(i = 0; i < 3; i++) {
    for(j = 0; j < 3; j++) {
      for(k = 0; k < 3; k++) {
        c[i][j] += a[i][k] + b[i][k];
      }
    }
  }
}

void matrix_subtract(int **a, int **b, int **c) {
  int i, j, k;
  for(i = 0; i < 3; i++) {
    for(j = 0; j < 3; j++) {
      for(k = 0; k < 3; k++) {
        c[i][j] += a[i][k] - b[i][k];
      }
    }
  }
}

void matrix_transpose(int **a, int **c) {
  int i, j, k;
  for(i = 0; i < 3; i++) {
    for(j = 0; j < 3; j++) {
      c[i][j] = a[j][i];
    }
  }
}

int main() {
  int a[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
  };

  int b[3][3] = {
    {10, 20, 30},
    {40, 50, 60},
    {70, 80, 90}
  };

  int c[3][3];

  matrix_multiply(a, b, c);
  matrix_add(a, b, c);
  matrix_subtract(a, b, c);
  matrix_transpose(a, c);

  printf("Multiplied matrix:\n");
  print_matrix(c);

  printf("Added matrixes:\n");
  print_matrix(c);

  printf("Subtracted matrixes:\n");
  print_matrix(c);

  printf("Transposed matrix:\n");
  print_matrix(c);

  return 0;
}

void print_matrix(int **matrix) {
  int i, j;
  for(i = 0; i < 3; i++) {
    for(j = 0; j < 3; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}