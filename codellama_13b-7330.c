//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define N 10
    #define P 0.5

    void percolation_simulation(int n, float p);
    void fill_site(int n, float p);
    int is_percolated(int n);

    int main() {
      int n = N;
      float p = P;

      percolation_simulation(n, p);

      return 0;
    }

    void percolation_simulation(int n, float p) {
      int i, j, count = 0;
      int grid[n][n];

      srand(time(NULL));

      for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
          grid[i][j] = rand() % 2;
        }
      }

      while (count < 100) {
        fill_site(n, p);
        count++;
      }

      if (is_percolated(n)) {
        printf("The system is percolated.\n");
      } else {
        printf("The system is not percolated.\n");
      }
    }

    void fill_site(int n, float p) {
      int i, j, k, l;
      int grid[n][n];

      for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
          if (grid[i][j] == 1) {
            for (k = 0; k < n; k++) {
              for (l = 0; l < n; l++) {
                if (grid[k][l] == 0 && rand() % 100 < p * 100) {
                  grid[k][l] = 1;
                }
              }
            }
          }
        }
      }
    }

    int is_percolated(int n) {
      int i, j;
      int grid[n][n];

      for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
          if (grid[i][j] == 1) {
            if (i == 0 || j == 0 || i == n - 1 || j == n - 1) {
              return 1;
            }
          }
        }
      }

      return 0;
    }