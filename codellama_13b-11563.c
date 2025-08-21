//Code Llama-13B DATASET v1.0 Category: Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int main() {
  int grid[MAX_ROWS][MAX_COLS] = {0};
  int row, col, row_sum, col_sum, diag_sum, anti_diag_sum;

  // Initialize the grid with random numbers
  srand(time(NULL));
  for (row = 0; row < MAX_ROWS; row++) {
    for (col = 0; col < MAX_COLS; col++) {
      grid[row][col] = rand() % 100;
    }
  }

  // Print the grid
  printf("The grid is:\n");
  for (row = 0; row < MAX_ROWS; row++) {
    for (col = 0; col < MAX_COLS; col++) {
      printf("%3d", grid[row][col]);
    }
    printf("\n");
  }

  // Calculate the row, column, diagonal, and anti-diagonal sums
  for (row = 0; row < MAX_ROWS; row++) {
    row_sum = 0;
    for (col = 0; col < MAX_COLS; col++) {
      row_sum += grid[row][col];
    }
    printf("The sum of row %d is %d\n", row, row_sum);
  }

  for (col = 0; col < MAX_COLS; col++) {
    col_sum = 0;
    for (row = 0; row < MAX_ROWS; row++) {
      col_sum += grid[row][col];
    }
    printf("The sum of column %d is %d\n", col, col_sum);
  }

  diag_sum = 0;
  for (row = 0; row < MAX_ROWS; row++) {
    diag_sum += grid[row][row];
  }
  printf("The sum of the diagonal is %d\n", diag_sum);

  anti_diag_sum = 0;
  for (row = 0; row < MAX_ROWS; row++) {
    anti_diag_sum += grid[row][MAX_ROWS - row - 1];
  }
  printf("The sum of the anti-diagonal is %d\n", anti_diag_sum);

  return 0;
}