//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10
#define PERCENTAGE 0.5

int main() {
  int i, j, count = 0;
  float rand_num;
  char grid[SIZE][SIZE];

  // Initialize the grid with empty cells
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      grid[i][j] = ' ';
    }
  }

  // Randomly fill in the grid with 'X's and 'O's
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      rand_num = (float)rand() / RAND_MAX;
      if (rand_num < PERCENTAGE) {
        grid[i][j] = 'X';
      } else {
        grid[i][j] = 'O';
      }
    }
  }

  // Print the grid
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      printf("%c ", grid[i][j]);
    }
    printf("\n");
  }

  // Count the number of 'X's in the grid
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      if (grid[i][j] == 'X') {
        count++;
      }
    }
  }

  // Print the number of 'X's
  printf("Number of 'X's in the grid: %d\n", count);

  return 0;
}