//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define CHUNK_SIZE (WIDTH * HEIGHT)

typedef struct {
    bool alive;
    int x, y;
} cell;

cell grid[WIDTH][HEIGHT];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[j][i].alive ? "██" : "██ ");
        }
        printf("\n");
    }
}

void set_cell_value(int x, int y, bool value) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    grid[x][y].alive = value;
}

int count_neighbors(int x, int y) {
    int neighbors = 0;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i == x && j == y) {
                continue;
            }

            if (x + i < 0 || x + i >= WIDTH || y + j < 0 || y + j >= HEIGHT) {
                continue;
            }

            neighbors += grid[x + i][y + j].alive;
        }
    }

    return neighbors;
}

void next_generation() {
    cell new_grid[WIDTH][HEIGHT];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(j, i);

            if (grid[j][i].alive) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[j][i].alive = false;
                }
            } else {
                if (neighbors == 3) {
                    new_grid[j][i].alive = true;
                }
            }
        }
    }

    memmove(grid, new_grid, CHUNK_SIZE * sizeof(cell));
}

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            set_cell_value(j, i, rand() % 2);
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_grid();

    for (int i = 0; i < 10; i++) {
        print_grid();
        next_generation();
        printf("\n");
    }

    return 0;
}