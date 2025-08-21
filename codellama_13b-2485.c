//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
/*
 * Percolation Simulator
 *
 * Author: [Your Name]
 * Date:   [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define P 0.5 // probability of a site being open
#define T 1000 // number of trials

// function to generate a random integer between 0 and N-1
int randint(int n) {
  return rand() % n;
}

int main() {
  // initialize the grid of sites
  int grid[N][N] = {0};

  // perform T trials
  for (int i = 0; i < T; i++) {
    // initialize the grid to all closed sites
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        grid[i][j] = 0;
      }
    }

    // open a random site
    int x = randint(N);
    int y = randint(N);
    grid[x][y] = 1;

    // perform a random walk on the grid
    while (1) {
      // generate a random direction (up, down, left, right)
      int dir = randint(4);

      // move in the chosen direction
      if (dir == 0) {
        x--;
      } else if (dir == 1) {
        x++;
      } else if (dir == 2) {
        y--;
      } else {
        y++;
      }

      // check if the new position is valid
      if (x < 0 || x >= N || y < 0 || y >= N) {
        break;
      }

      // check if the new position is open
      if (grid[x][y] == 1) {
        break;
      }
    }

    // check if the system percolates
    if (x == 0 || x == N-1 || y == 0 || y == N-1) {
      printf("The system percolates after %d trials\n", i+1);
      break;
    }
  }

  return 0;
}