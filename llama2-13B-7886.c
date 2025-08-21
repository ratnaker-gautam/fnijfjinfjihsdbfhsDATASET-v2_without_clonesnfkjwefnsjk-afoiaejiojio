//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Matrix operations
void matrix_multiply(int (*a)[4], int (*b)[4], int (*c)[4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int sum = 0;
      for (int k = 0; k < 4; k++) {
        sum += a[i][k] * b[k][j];
      }
      c[i][j] = sum;
    }
  }
}

void matrix_add(int (*a)[4], int (*b)[4], int (*c)[4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      c[i][j] = a[i][j] + b[i][j];
    }
  }
}

void matrix_subtract(int (*a)[4], int (*b)[4], int (*c)[4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      c[i][j] = a[i][j] - b[i][j];
    }
  }
}

void matrix_transpose(int (*a)[4], int (*b)[4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      b[j][i] = a[i][j];
    }
  }
}

int main() {
  int a[4][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
  int b[4][4] = {{17, 18, 19, 20}, {21, 22, 23, 24}, {25, 26, 27, 28}, {29, 30, 31, 32}};
  int c[4][4];

  // Matrix multiplication
  matrix_multiply(a, b, c);
  printf("Matrix multiplication result: \n");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  // Matrix addition
  matrix_add(a, b, c);
  printf("Matrix addition result: \n");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  // Matrix subtraction
  matrix_subtract(a, b, c);
  printf("Matrix subtraction result: \n");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  // Matrix transpose
  matrix_transpose(a, b);
  printf("Matrix transpose result: \n");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      printf("%d ", b[j][i]);
    }
    printf("\n");
  }

  return 0;
}