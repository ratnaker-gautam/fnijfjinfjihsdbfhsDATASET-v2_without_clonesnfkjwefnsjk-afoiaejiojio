//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NEIGHBOR_COUNT 8
#define ALIVE 1
#define DEAD 0

typedef struct {
    int x;
    int y;
    int status;
} Cell;

Cell grid[WIDTH][HEIGHT];

void initializeGrid() {
    srand(time(0));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].status = rand() % 2;
            grid[i][j].x = i;
            grid[i][j].y = j;
        }
    }
}

void printGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].status == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(Cell cell) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int neighborX = cell.x + i;
            int neighborY = cell.y + j;
            if (neighborX >= 0 && neighborX < WIDTH && neighborY >= 0 && neighborY < HEIGHT) {
                count += grid[neighborX][neighborY].status;
            }
        }
    }
    return count;
}

void updateGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = countNeighbors(grid[i][j]);
            if (grid[i][j].status == ALIVE) {
                if (neighbors < 2) {
                    grid[i][j].status = DEAD;
                }
            } else if (grid[i][j].status == DEAD) {
                if (neighbors == 3) {
                    grid[i][j].status = ALIVE;
                }
            }
        }
    }
}

int main() {
    initializeGrid();
    printGrid();
    while (1) {
        updateGrid();
        printGrid();
        usleep(100000);
    }
    return 0;
}