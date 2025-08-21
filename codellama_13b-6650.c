//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  #define MAX_ITER 100
  #define MAX_SIZE 10

  int main() {
      int i, j, k, iter, size;
      float percolation_probability;

      // Initialize random number generator
      srand(time(NULL));

      // Loop over different grid sizes
      for (size = 1; size <= MAX_SIZE; size++) {
          // Initialize percolation probability to 0
          percolation_probability = 0.0;

          // Loop over iterations
          for (iter = 0; iter < MAX_ITER; iter++) {
              // Initialize grid with random sites
              int grid[size][size];
              for (i = 0; i < size; i++) {
                  for (j = 0; j < size; j++) {
                      grid[i][j] = rand() % 2;
                  }
              }

              // Loop over sites
              for (i = 0; i < size; i++) {
                  for (j = 0; j < size; j++) {
                      // If site is open and not part of a cluster, find connected sites and mark them as part of a cluster
                      if (grid[i][j] == 1 && grid[i][j] != 2) {
                          int cluster_size = 0;
                          for (k = 0; k < size; k++) {
                              if (grid[i][k] == 1 && grid[i][k] != 2) {
                                  cluster_size++;
                                  grid[i][k] = 2;
                              }
                          }

                          // If cluster size is equal to grid size, percolation has occurred
                          if (cluster_size == size) {
                              percolation_probability++;
                              break;
                          }
                      }
                  }
              }
          }

          // Calculate percolation probability
          percolation_probability /= MAX_ITER;

          // Print results
          printf("Size: %d, Percolation Probability: %f\n", size, percolation_probability);
      }

      return 0;
  }