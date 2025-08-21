//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Function to perform a matrix multiplication
void matrix_mult(int a[][3], int b[][3], int c[][3]) {
  int i, j, k;
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      for (k = 0; k < 3; k++) {
        c[i][j] += a[i][k] * b[k][j];
      }
    }
  }
}

// Function to perform a matrix addition
void matrix_add(int a[][3], int b[][3], int c[][3]) {
  int i, j, k;
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      for (k = 0; k < 3; k++) {
        c[i][j] += a[i][k] + b[i][k];
      }
    }
  }
}

int main() {
  int a[][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int b[][3] = {{10, 20, 30}, {40, 50, 60}, {70, 80, 90}};
  int c[][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

  matrix_mult(a, b, c);
  matrix_add(a, b, c);

  printf("Matrix multiplication result: \n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  printf("Matrix addition result: \n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  return 0;
}