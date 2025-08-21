//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 500
#define DROP_RATE 0.5
#define NUM_DROPS 1000

int grid[MAX_SIZE][MAX_SIZE];
int num_drops;
int num_filled;

void init_grid() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop(int x, int y) {
    if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
        return;
    }

    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        num_filled++;
    } else if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_filled++;
    }
}

int count_neighbors(int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == 1 && j == 1)) {
                continue;
            }

            int nx = x + i;
            int ny = y + j;

            if (nx >= 0 && nx < MAX_SIZE && ny >= 0 && ny < MAX_SIZE) {
                if (grid[nx][ny] == 1) {
                    count++;
                }
            }
        }
    }

    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
        return;
    }

    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        num_filled++;
    } else if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_filled++;
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % MAX_SIZE;
        int y = rand() % MAX_SIZE;

        if (grid[x][y] == 0) {
            drop(x, y);
        }
    }

    printf("Num filled: %d\n", num_filled);

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 0) {
                percolate(i, j);
            }
        }
    }

    printf("Num drops: %d\n", num_drops);

    return 0;
}