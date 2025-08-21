//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define GRID_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Cell;

bool is_alive(int grid[HEIGHT][WIDTH], int x, int y) {
    return grid[y][x] > 0;
}

void print_grid(const int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(is_alive(grid, x, y) ? "#" : ".");
        }
        printf("\n");
    }
}

void randomize_grid(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i / WIDTH][i % WIDTH] = rand() % 3;
    }
}

int count_neighbors(const int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int ny = y - 1; ny <= y + 1; ny++) {
        for (int nx = x - 1; nx <= x + 1; nx++) {
            if (!(nx == x && ny == y)) {
                count += is_alive(grid, nx, ny) ? 1 : 0;
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);

            if (is_alive(grid, x, y)) {
                new_grid[y][x] = (neighbors < 2 || neighbors > 3) ? 0 : 1;
            } else {
                new_grid[y][x] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];

    randomize_grid(grid);

    printf("Initial state:\n");
    print_grid(grid);

    for (int i = 0; i < 5; i++) {
        update_grid(grid);
        printf("\nNew state %d:\n", i + 1);
        print_grid(grid);
    }

    return 0;
}