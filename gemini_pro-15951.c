//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int main() {
  int matrix[N][N], i, j;
  srand(time(NULL));
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) matrix[i][j] = rand() % 100;
  printf("Matrix:\n");
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) printf("%d ", matrix[i][j]);
    printf("\n");
  }
  int sum = 0;
  for (i = 0; i < N; i++) sum += matrix[i][i];
  printf("Sum of the main diagonal: %d\n", sum);
  int min = matrix[0][0];
  int max = matrix[0][0];
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) {
      if (matrix[i][j] < min) min = matrix[i][j];
      if (matrix[i][j] > max) max = matrix[i][j];
    }
  printf("Minimum element: %d\n", min);
  printf("Maximum element: %d\n", max);
  int count = 0;
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) if (matrix[i][j] % 2 == 0) count++;
  printf("Number of even elements: %d\n", count);
  int sum_cols[N], sum_rows[N];
  for (i = 0; i < N; i++) {
    sum_cols[i] = 0;
    sum_rows[i] = 0;
  }
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) {
      sum_cols[i] += matrix[i][j];
      sum_rows[i] += matrix[j][i];
    }
  printf("Sums of the columns:\n");
  for (i = 0; i < N; i++) printf("%d ", sum_cols[i]);
  printf("\n");
  printf("Sums of the rows:\n");
  for (i = 0; i < N; i++) printf("%d ", sum_rows[i]);
  printf("\n");
  int saddle_points = 0;
  for (i = 0; i < N; i++) {
    min = matrix[i][0];
    j = 0;
    while (j < N) {
      if (matrix[i][j] < min) min = matrix[i][j];
      j++;
    }
    max = matrix[i][0];
    j = 0;
    while (j < N) {
      if (matrix[i][j] > max) max = matrix[i][j];
      j++;
    }
    for (j = 0; j < N; j++) {
      if (matrix[i][j] == min && matrix[i][j] == max) saddle_points++;
    }
  }
  printf("Number of saddle points: %d\n", saddle_points);
  return 0;
}