//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
// Game of Life in a Sherlock Holmes style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

void print_grid(Cell grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Cell cell = grid[y][x];
            if (cell.alive) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(Cell grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int ny = y + dy;
            int nx = x + dx;
            if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH) {
                if (grid[ny][nx].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid(Cell grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int count = count_neighbors(grid, x, y);
            Cell cell = grid[y][x];
            if (cell.alive) {
                if (count < 2 || count > 3) {
                    cell.alive = 0;
                }
            } else {
                if (count == 3) {
                    cell.alive = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Cell grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].x = x;
            grid[y][x].y = y;
            grid[y][x].alive = rand() % 2;
        }
    }
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        print_grid(grid);
        sleep(1);
    }
    return 0;
}