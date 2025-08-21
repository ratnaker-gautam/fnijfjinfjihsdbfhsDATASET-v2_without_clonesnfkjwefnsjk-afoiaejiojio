//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    bool alive;
    int age;
} Cell;

Cell grid[WIDTH][HEIGHT];

void initGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = false;
            grid[i][j].age = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[j][i].alive ? 'X' : ' ');
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
                continue;
            }
            if (grid[nx][ny].alive) {
                count++;
            }
        }
    }
    return count;
}

void updateGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j].alive) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].alive = false;
                } else {
                    grid[i][j].age++;
                }
            } else {
                if (neighbors == 3) {
                    grid[i][j].alive = true;
                    grid[i][j].age = 1;
                }
            }
        }
    }
}

int main() {
    initGrid();

    // Add some initial cells
    grid[20][10].alive = true;
    grid[21][10].alive = true;
    grid[22][10].alive = true;
    grid[20][11].alive = true;
    grid[22][11].alive = true;

    while (true) {
        printGrid();
        updateGrid();
        sleep(1);
    }

    return 0;
}