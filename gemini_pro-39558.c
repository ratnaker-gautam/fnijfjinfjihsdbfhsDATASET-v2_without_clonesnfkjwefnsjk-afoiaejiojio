//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define HEIGHT 20
#define WIDTH 80
#define ALIVE '#'
#define DEAD ' '

char grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH) {
                if (grid[x + i][y + j] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_grid() {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = count_neighbours(i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbours == 2 || neighbours == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            } else {
                if (neighbours == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }
    memcpy(grid, new_grid, sizeof(grid));
}

int main() {
    init_grid();
    grid[10][10] = ALIVE;
    grid[10][11] = ALIVE;
    grid[10][12] = ALIVE;
    grid[11][11] = ALIVE;
    while (1) {
        print_grid();
        update_grid();
        sleep(1);
    }
    return 0;
}