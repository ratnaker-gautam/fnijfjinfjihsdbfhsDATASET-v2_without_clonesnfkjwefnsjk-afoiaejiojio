//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31

typedef struct {
    bool alive;
    int x, y;
} Cell;

Cell grid[HEIGHT][WIDTH];

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(grid[y][x].alive ? "#" : ".");
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (x + i < 0 || x + i >= WIDTH || y + j < 0 || y + j >= HEIGHT) continue;
            if (grid[y + j][x + i].alive) count++;
        }
    }
    return count;
}

void update_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(x, y);
            if (grid[y][x].alive && (neighbors < 2 || neighbors > 3)) {
                grid[y][x].alive = false;
            } else if (!grid[y][x].alive && neighbors == 3) {
                grid[y][x].alive = true;
            }
        }
    }
}

void randomize_grid() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].alive = rand() % 2;
        }
    }
}

int main() {
    randomize_grid();
    int generation = 0;

    while (true) {
        update_grid();
        print_grid();
        printf("Generation: %d\n", generation++);
        getchar();
    }

    return 0;
}