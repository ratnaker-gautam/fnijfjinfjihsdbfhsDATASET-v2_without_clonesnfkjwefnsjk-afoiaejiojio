//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Size of the grid

int main() {
    int grid[N][N], visited[N][N], temp, i, j, num_open, num_neighbors;
    int seed = time(NULL);

    srand(seed); // Set seed for random number generator

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 1; // Initialize all cells as open
        }
    }

    num_open = 0; // Initialize number of open cells

    while (num_open < N * N) {
        temp = rand() % (N * N);
        i = temp / N;
        j = temp % N;

        if (grid[i][j] == 0) {
            visited[i][j] = 1; // Mark cell as visited

            num_neighbors = 0; // Initialize number of neighbors

            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if (k == 0 && l == 0) continue;

                    if (i + k >= 0 && i + k < N && j + l >= 0 && j + l < N) {
                        if (!visited[i + k][j + l] && grid[i + k][j + l] == 1) {
                            num_neighbors++; // Increase number of neighbors
                        }
                    }
                }
            }

            if (num_neighbors > 0) {
                grid[i][j] = 0; // Close the cell
                num_open--; // Decrease number of open cells
            }
        }
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}