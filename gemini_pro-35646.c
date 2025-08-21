//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define NEIGHBORS 8

typedef struct {
    bool alive;
    int neighborCount;
} Cell;

Cell grid[HEIGHT][WIDTH];

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].neighborCount = 0;
        }
    }
}

void countNeighbors() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].neighborCount = 0;
            for (int x = i - 1; x <= i + 1; x++) {
                for (int y = j - 1; y <= j + 1; y++) {
                    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && !(x == i && y == j) && grid[x][y].alive) {
                        grid[i][j].neighborCount++;
                    }
                }
            }
        }
    }
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].alive) {
                if (grid[i][j].neighborCount < 2 || grid[i][j].neighborCount > 3) {
                    grid[i][j].alive = false;
                }
            } else {
                if (grid[i][j].neighborCount == 3) {
                    grid[i][j].alive = true;
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j].alive ? '#' : '.');
        }
        printf("\n");
    }
}

int main() {
    initGrid();

    while (true) {
        countNeighbors();
        updateGrid();
        printGrid();
        getchar();
    }

    return 0;
}