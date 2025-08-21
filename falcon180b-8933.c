//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBORS 8

typedef struct {
    int x, y;
} Cell;

Cell grid[WIDTH][HEIGHT];

void init() {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

void print_grid() {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            printf(" ");
        }
        printf("\n");
    }
}

int count_neighbors(Cell cell) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i == 0 && j == 0) || (i == 0 && j == -1) || (i == 0 && j == 1) || (i == -1 && j == 0) || (i == 1 && j == 0)) {
                continue;
            }
            Cell neighbor = {cell.x + i, cell.y + j};
            if (neighbor.x >= 0 && neighbor.x < WIDTH && neighbor.y >= 0 && neighbor.y < HEIGHT && grid[neighbor.x][neighbor.y].x == 1) {
                ++count;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            int neighbors = count_neighbors(grid[i][j]);
            if (grid[i][j].x == 1 && (neighbors < 2 || neighbors > 3)) {
                grid[i][j].x = 0;
            } else if (grid[i][j].x == 0 && neighbors == 3) {
                grid[i][j].x = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < 10; ++i) {
        print_grid();
        next_generation();
        usleep(100000);
    }
    return 0;
}