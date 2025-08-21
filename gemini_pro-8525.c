//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <stdbool.h>
#include <assert.h>
#include <math.h>

#define PRINT_MATRIX 0
#define P_CELL_OPEN 0.6
#define MATRIX_SIZE 20

typedef uint32_t matrix_t;

matrix_t matrix[MATRIX_SIZE][MATRIX_SIZE];

void init_matrix() {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) {
      float r = (float)rand() / (float)RAND_MAX;
      matrix[i][j] = (r < P_CELL_OPEN);
    }
  }
}

void print_matrix() {
  if (PRINT_MATRIX) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
      for (int j = 0; j < MATRIX_SIZE; j++) {
        printf("%d ", matrix[i][j]);
      }
      printf("\n");
    }
    printf("\n");
  }
}

int count_neighbours(int i, int j) {
  int count = 0;
  if (i > 0) count += matrix[i - 1][j];
  if (i < MATRIX_SIZE - 1) count += matrix[i + 1][j];
  if (j > 0) count += matrix[i][j - 1];
  if (j < MATRIX_SIZE - 1) count += matrix[i][j + 1];
  return count;
}

bool is_percolating() {
  for (int i = 0; i < MATRIX_SIZE; i++) {
    if (matrix[i][0] == 1) {
      bool visited[MATRIX_SIZE][MATRIX_SIZE];
      for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) { visited[i][j] = false; }
      }
      int stack_i[MATRIX_SIZE * MATRIX_SIZE];
      int stack_j[MATRIX_SIZE * MATRIX_SIZE];
      int stack_top = 0;
      stack_i[stack_top] = i;
      stack_j[stack_top] = 0;
      visited[i][0] = true;
      while (stack_top >= 0) {
        int i = stack_i[stack_top];
        int j = stack_j[stack_top];
        stack_top--;
        if (matrix[i][j] == 1) {
          if (i == MATRIX_SIZE - 1) return true;
          if (i > 0 && !visited[i - 1][j] && matrix[i - 1][j] == 1) {
            stack_top++;
            stack_i[stack_top] = i - 1;
            stack_j[stack_top] = j;
            visited[i - 1][j] = true;
          }
          if (i < MATRIX_SIZE - 1 && !visited[i + 1][j] && matrix[i + 1][j] == 1) {
            stack_top++;
            stack_i[stack_top] = i + 1;
            stack_j[stack_top] = j;
            visited[i + 1][j] = true;
          }
          if (j > 0 && !visited[i][j - 1] && matrix[i][j - 1] == 1) {
            stack_top++;
            stack_i[stack_top] = i;
            stack_j[stack_top] = j - 1;
            visited[i][j - 1] = true;
          }
          if (j < MATRIX_SIZE - 1 && !visited[i][j + 1] && matrix[i][j + 1] == 1) {
            stack_top++;
            stack_i[stack_top] = i;
            stack_j[stack_top] = j + 1;
            visited[i][j + 1] = true;
          }
        }
      }
    }
  }
  return false;
}

int main() {
  srand(time(NULL));
  init_matrix();
  print_matrix();
  printf("Is percolating: %s\n", is_percolating() ? "yes" : "no");
  return 0;
}