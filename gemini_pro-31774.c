//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20
#define P 0.5

typedef enum {UNBLOCKED, BLOCKED} CELLSTATE;

CELLSTATE grid[N][N];

void init_grid()
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < RAND_MAX * P) ? UNBLOCKED : BLOCKED;
        }
    }
}

void print_grid()
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c", grid[i][j] == UNBLOCKED ? '.' : '#');
        }
        printf("\n");
    }
}

int count_blocked_neighbors(int x, int y)
{
    int count = 0;
    if (x > 0 && grid[x - 1][y] == BLOCKED) count++;
    if (x < N - 1 && grid[x + 1][y] == BLOCKED) count++;
    if (y > 0 && grid[x][y - 1] == BLOCKED) count++;
    if (y < N - 1 && grid[x][y + 1] == BLOCKED) count++;
    return count;
}

int main()
{
    srand(time(NULL));

    printf("Initial grid:\n");
    init_grid();
    print_grid();

    // Simulate percolation.
    int num_blocked;
    int num_iterations = 0;
    do {
        num_blocked = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == UNBLOCKED) {
                    num_blocked += count_blocked_neighbors(i, j);
                }
            }
        }

        // Update the grid.
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == UNBLOCKED) {
                    if (num_blocked >= 2) {
                        grid[i][j] = BLOCKED;
                    }
                }
            }
        }

        num_iterations++;
    } while (num_blocked > 0);

    printf("\nFinal grid after %d iterations:\n", num_iterations);
    print_grid();

    return 0;
}