//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: Linus Torvalds
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  #define MATRIX_SIZE 10
  #define MAX_ELEMENT_VALUE 100

  typedef struct {
    int row;
    int col;
    int value;
  } matrix_element_t;

  void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        printf("%d ", matrix[i][j]);
      }
      printf("\n");
    }
  }

  void initialize_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        matrix[i][j] = rand() % MAX_ELEMENT_VALUE;
      }
    }
  }

  void print_matrix_sum(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int sum = 0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        sum += matrix[i][j];
      }
    }
    printf("Sum of all elements in the matrix: %d\n", sum);
  }

  void print_matrix_max(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int max = 0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        if (matrix[i][j] > max) {
          max = matrix[i][j];
        }
      }
    }
    printf("Maximum element in the matrix: %d\n", max);
  }

  void print_matrix_min(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int min = 0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        if (matrix[i][j] < min) {
          min = matrix[i][j];
        }
      }
    }
    printf("Minimum element in the matrix: %d\n", min);
  }

  void print_matrix_diagonal_sum(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int sum = 0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
      sum += matrix[i][i];
    }
    printf("Sum of all diagonal elements in the matrix: %d\n", sum);
  }

  int main(void) {
    int matrix[MATRIX_SIZE][MATRIX_SIZE];

    initialize_matrix(matrix);
    print_matrix(matrix);
    print_matrix_sum(matrix);
    print_matrix_max(matrix);
    print_matrix_min(matrix);
    print_matrix_diagonal_sum(matrix);

    return 0;
  }