//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31
#define BOUNDARY 1

typedef struct {
    int x;
    int y;
} cell;

bool is_alive(int grid[WIDTH][HEIGHT], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return BOUNDARY;
    return grid[x][y];
}

int count_neighbors(int grid[WIDTH][HEIGHT], int x, int y) {
    int neighbors = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i == x && j == y) continue;
            if (!is_alive(grid, i, j)) continue;
            neighbors++;
        }
    }
    return neighbors;
}

void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(is_alive(grid, i, j) ? "#" : ".");
        }
        printf("\n");
    }
}

void next_generation(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = count_neighbors(grid, i, j);
            new_grid[i][j] = (is_alive(grid, i, j) && (neighbors == 2 || neighbors == 3)) || (!is_alive(grid, i, j) && neighbors == 3);
        }
    }

    memcpy(grid, new_grid, sizeof(new_grid));
}

void init_random(int grid[WIDTH][HEIGHT]) {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int main() {
    int grid[WIDTH][HEIGHT];
    init_random(grid);

    for (int i = 0; i < 10; i++) {
        print_grid(grid);
        next_generation(grid);
        printf("\n");
    }

    return 0;
}