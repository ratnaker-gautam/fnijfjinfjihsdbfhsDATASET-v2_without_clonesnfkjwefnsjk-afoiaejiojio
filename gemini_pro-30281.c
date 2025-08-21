//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100

// Function to initialize a matrix with random values
void init_matrix(int matrix[ROWS][COLS]) {
  srand(time(NULL));
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      matrix[i][j] = rand() % 100;
    }
  }
}

// Function to transpose a matrix
void transpose_matrix(int matrix[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = i + 1; j < COLS; j++) {
      int temp = matrix[i][j];
      matrix[i][j] = matrix[j][i];
      matrix[j][i] = temp;
    }
  }
}

void print_matrix(int matrix[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", matrix[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int matrix[ROWS][COLS];

  init_matrix(matrix);
  printf("Original matrix:\n");
  print_matrix(matrix);

  transpose_matrix(matrix);
  printf("\nTransposed matrix:\n");
  print_matrix(matrix);

  return 0;
}