//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIDTH 64
#define HEIGHT 64

typedef struct {
    int x, y;
} cell;

cell grid[WIDTH][HEIGHT];

void print_grid() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(grid[j][i].x ? "O" : ".");
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int i, j, count = 0;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + j < 0 || x + j >= WIDTH || y + i < 0 || y + i >= HEIGHT) continue;
            count += grid[x + j][y + i].x;
        }
    }

    return count;
}

void update_grid() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(j, i);

            if (grid[j][i].x) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[j][i].x = 0;
                }
            } else {
                if (neighbors == 3) {
                    grid[j][i].x = 1;
                }
            }
        }
    }
}

int main() {
    int i, j;

    memset(grid, 0, sizeof(grid));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i < 2 || i > HEIGHT - 2 || j < 2 || j > WIDTH - 2) {
                grid[j][i].x = 1;
            }
        }
    }

    for (int step = 0; step < 100; step++) {
        print_grid();
        update_grid();
        system("clear"); // or cls for windows
    }

    return 0;
}