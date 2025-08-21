//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

char grid[HEIGHT][WIDTH];
int neighbors[HEIGHT][WIDTH];

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x == 0 && y == 0) continue;
                    if (i + x < 0 || i + x >= HEIGHT) continue;
                    if (j + y < 0 || j + y >= WIDTH) continue;
                    count += grid[i + x][j + y];
                }
            }
            neighbors[i][j] = count;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                if (neighbors[i][j] < 2 || neighbors[i][j] > 3) {
                    grid[i][j] = 0;
                }
            } else {
                if (neighbors[i][j] == 3) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initGrid();

    while (1) {
        printGrid();
        updateGrid();
    }

    return 0;
}