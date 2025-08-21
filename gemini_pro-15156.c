//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define N 100
#define P 0.5

int main() {
  int grid[N][N], open[N][N];
  int i, j, k, l, count;
  double prob;

  // Initialize the grid
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = 0;
      open[i][j] = 0;
    }
  }

  // Open cells with probability p
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      prob = (double)rand() / RAND_MAX;
      if (prob < P) {
        grid[i][j] = 1;
      }
    }
  }

  // Perform percolation
  count = 0;
  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 1 && !open[i][j]) {
        // Perform DFS to find all connected cells
        k = i;
        l = j;
        while (k >= 0 && k < N && l >= 0 && l < N && grid[k][l] == 1 && !open[k][l]) {
          open[k][l] = 1;
          count++;
          k++;
          l++;
        }
        k = i;
        l = j;
        while (k >= 0 && k < N && l >= 0 && l < N && grid[k][l] == 1 && !open[k][l]) {
          open[k][l] = 1;
          count++;
          k--;
          l++;
        }
        k = i;
        l = j;
        while (k >= 0 && k < N && l >= 0 && l < N && grid[k][l] == 1 && !open[k][l]) {
          open[k][l] = 1;
          count++;
          k++;
          l--;
        }
        k = i;
        l = j;
        while (k >= 0 && k < N && l >= 0 && l < N && grid[k][l] == 1 && !open[k][l]) {
          open[k][l] = 1;
          count++;
          k--;
          l--;
        }
      }
    }
  }

  // Print the number of open cells
  printf("%d\n", count);

  return 0;
}