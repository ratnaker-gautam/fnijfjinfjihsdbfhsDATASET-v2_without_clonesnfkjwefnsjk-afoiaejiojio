//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define N_STEPS 100

int grid[SIZE][SIZE];
int num_sites = 0;

void init_grid() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_site(int x, int y) {
    grid[x][y] = 1;
    num_sites++;
}

int count_neighbors(int x, int y) {
    int count = 0;

    if (x > 0 && grid[x - 1][y] == 1)
        count++;
    if (x < SIZE - 1 && grid[x + 1][y] == 1)
        count++;
    if (y > 0 && grid[x][y - 1] == 1)
        count++;
    if (y < SIZE - 1 && grid[x][y + 1] == 1)
        count++;

    return count;
}

int percolate(int x, int y) {
    int count = count_neighbors(x, y);

    if (count == 0 && grid[x][y] == 1) {
        grid[x][y] = 2;
        num_sites--;
        return 1;
    } else if (count == 1 && grid[x][y] == 0) {
        grid[x][y] = 1;
        num_sites++;
        return 1;
    }

    return 0;
}

void simulate() {
    int i, j, x, y;
    int percolated = 0;

    srand(time(NULL));

    for (i = 0; i < N_STEPS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;

        if (grid[x][y] == 0) {
            add_site(x, y);
            percolated += percolate(x, y);
        }
    }

    printf("Percolation threshold: %.2f\n", (double)percolated / N_STEPS);
}

int main() {
    int i, j;

    init_grid();

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0)
                add_site(i, j);
        }
    }

    simulate();

    return 0;
}