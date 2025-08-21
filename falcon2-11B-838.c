//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define TOTAL_PARTICLES 1000

typedef struct {
    int x;
    int y;
} particle;

particle particles[TOTAL_PARTICLES];
int grid[GRID_SIZE][GRID_SIZE];

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < TOTAL_PARTICLES; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        particles[i].x = x;
        particles[i].y = y;
    }

    int percolation_count = 0;

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    for (int i = 0; i < TOTAL_PARTICLES; i++) {
        int x = particles[i].x;
        int y = particles[i].y;

        if (grid[x][y] == 1) {
            continue;
        }

        grid[x][y] = 1;

        if (x > 0 && grid[x - 1][y] == 1) {
            particles[i].x = x - 1;
            percolation_count++;
        }

        if (x < GRID_SIZE - 1 && grid[x + 1][y] == 1) {
            particles[i].x = x + 1;
            percolation_count++;
        }

        if (y > 0 && grid[x][y - 1] == 1) {
            particles[i].y = y - 1;
            percolation_count++;
        }

        if (y < GRID_SIZE - 1 && grid[x][y + 1] == 1) {
            particles[i].y = y + 1;
            percolation_count++;
        }
    }

    printf("Percolation count: %d\n", percolation_count);

    return 0;
}