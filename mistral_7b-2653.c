//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 51
#define HEIGHT 31

typedef struct {
    bool alive;
    int x, y;
} Cell;

Cell grid[WIDTH][HEIGHT];

void init_random(int density) {
    srand(time(NULL));
    for (size_t x = 0; x < WIDTH; x++) {
        for (size_t y = 0; y < HEIGHT; y++) {
            if (rand() % 100 < density) {
                grid[x][y].alive = true;
                grid[x][y].x = x;
                grid[x][y].y = y;
            }
        }
    }
}

void print_grid() {
    for (size_t y = 0; y < HEIGHT; y++) {
        for (size_t x = 0; x < WIDTH; x++) {
            if (grid[x][y].alive)
                printf("[ ]");
            else
                printf("[O]");
        }
        printf("\n");
    }
}

int live_neighbors(size_t x, size_t y) {
    int count = 0;
    for (size_t dx = -1; dx <= 1; dx++) {
        for (size_t dy = -1; dy <= 1; dy++) {
            if (dx != 0 || dy != 0) {
                size_t nx = x + dx, ny = y + dy;
                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                    if (grid[nx][ny].alive)
                        count++;
                }
            }
        }
    }
    return count;
}

void next_generation() {
    Cell new_grid[WIDTH][HEIGHT];

    for (size_t x = 0; x < WIDTH; x++) {
        for (size_t y = 0; y < HEIGHT; y++) {
            int neighbors = live_neighbors(x, y);
            if (grid[x][y].alive) {
                if (neighbors < 2 || neighbors > 3)
                    new_grid[x][y].alive = false;
            } else {
                if (neighbors == 3)
                    new_grid[x][y].alive = true;
            }
            new_grid[x][y].x = x;
            new_grid[x][y].y = y;
        }
    }

    for (size_t x = 0; x < WIDTH; x++) {
        for (size_t y = 0; y < HEIGHT; y++) {
            grid[x][y] = new_grid[x][y];
        }
    }
}

int main() {
    int density = 15;
    init_random(density);

    printf("Initial state:\n");
    print_grid();

    for (int i = 0; i < 5; i++) {
        next_generation();
        printf("\nGeneration %d:\n", i + 1);
        print_grid();
        sleep(1);
        system("clear");
    }

    return 0;
}