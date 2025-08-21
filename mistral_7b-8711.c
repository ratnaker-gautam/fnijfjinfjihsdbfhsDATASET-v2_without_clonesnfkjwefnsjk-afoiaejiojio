//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH  40
#define HEIGHT 20

typedef struct { int x, y; } point;

bool is_alive(int grid[HEIGHT][WIDTH], int x, int y) {
    return grid[y][x];
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = y - 1; i <= y + 1; i++) {
        for (int j = x - 1; j <= x + 1; j++) {
            if (i == y && j == x) continue;
            if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) continue;
            if (is_alive(grid, j, i)) count++;
        }
    }
    return count;
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(is_alive(grid, j, i) ? "#" : ".");
        }
        printf("\n");
    }
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, j, i);

            if (is_alive(grid, j, i)) {
                new_grid[i][j] = (neighbors < 2 || neighbors > 3) ? 0 : 1;
            } else {
                new_grid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = new_grid[i][j];
}

int main() {
    srand(time(NULL));

    int grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = rand() % 2;

    int iterations = 5;

    printf("Initial state:\n");
    print_grid(grid);

    for (int i = 0; i < iterations; i++) {
        update_grid(grid);
        printf("\nIteration %d:\n", i + 1);
        print_grid(grid);
        printf("\n");
    }

    return 0;
}