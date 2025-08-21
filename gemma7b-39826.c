//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdlib.h>
#include <time.h>

#define DIM 512

int main() {
    int **grid = NULL;
    int n, m, i, j, p, x, y;

    n = m = DIM;
    grid = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++) {
        grid[i] = (int *)malloc(m * sizeof(int));
    }

    srand(time(NULL));
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    p = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                x = i;
                y = j;
                percolation(x, y, grid);
                p++;
            }
        }
    }

    printf("Number of particles: %d\n", p);

    return 0;
}

void percolation(int x, int y, int **grid) {
    int i, j;

    if (grid[x][y] == 0) {
        return;
    }

    grid[x][y] = 0;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (x + i >= 0 && x + i < DIM && y + j >= 0 && y + j < DIM && grid[x + i][y + j] == 1) {
                percolation(x + i, y + j, grid);
            }
        }
    }
}