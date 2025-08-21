//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define MAX_ITERATIONS 1000
#define PROBABILITY 0.5

struct {
    int x, y;
} grid[MAX_SIZE][MAX_SIZE];

int is_valid(int x, int y) {
    return (x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE);
}

void init_grid() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", grid[i][j].x * MAX_SIZE + grid[i][j].y);
        }
        printf("\n");
    }
}

void percolate(int x, int y, int iterations) {
    if (iterations == MAX_ITERATIONS) {
        printf("Percolation occurred at (%d, %d)\n", x, y);
        exit(0);
    }

    if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
        return;
    }

    if (grid[x][y].x == -1 || grid[x][y].y == -1) {
        return;
    }

    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (is_valid(x + i, y + j)) {
                if (grid[x + i][y + j].x == -1 && grid[x + i][y + j].y == -1) {
                    grid[x + i][y + j].x = x;
                    grid[x + i][y + j].y = y;
                    neighbors++;
                }
            }
        }
    }

    if (neighbors == 0) {
        percolate(x, y, iterations + 1);
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (rand() % 100 < PROBABILITY) {
                grid[i][j].x = -1;
            }
        }
    }

    draw_grid();

    percolate(0, 0, 0);

    return 0;
}