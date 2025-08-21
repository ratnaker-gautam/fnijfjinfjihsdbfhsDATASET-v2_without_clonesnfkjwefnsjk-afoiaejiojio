//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

enum Cell {
    DEAD = 0,
    ALIVE = 1
};

typedef struct {
    int row;
    int col;
} CellCoords;

typedef struct {
    CellCoords pos;
    enum Cell state;
} Cell;

Cell grid[ROWS][COLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].pos.row = i;
            grid[i][j].pos.col = j;
            grid[i][j].state = DEAD;
        }
    }
    int x = rand() % ROWS;
    int y = rand() % COLS;
    grid[x][y].state = ALIVE;
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].state == ALIVE) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int deadCount = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = 0;
            if (i > 0 && grid[i-1][j].state == ALIVE) liveNeighbors++;
            if (i < ROWS-1 && grid[i+1][j].state == ALIVE) liveNeighbors++;
            if (j > 0 && grid[i][j-1].state == ALIVE) liveNeighbors++;
            if (j < COLS-1 && grid[i][j+1].state == ALIVE) liveNeighbors++;
            if (i > 0 && j > 0 && grid[i-1][j-1].state == ALIVE) liveNeighbors++;
            if (i > 0 && j < COLS-1 && grid[i-1][j+1].state == ALIVE) liveNeighbors++;
            if (i < ROWS-1 && j > 0 && grid[i+1][j-1].state == ALIVE) liveNeighbors++;
            if (i < ROWS-1 && j < COLS-1 && grid[i+1][j+1].state == ALIVE) liveNeighbors++;

            if (grid[i][j].state == ALIVE) {
                if (liveNeighbors < 2 || liveNeighbors > 3) {
                    grid[i][j].state = DEAD;
                    deadCount++;
                }
            } else {
                if (liveNeighbors == 3) {
                    grid[i][j].state = ALIVE;
                }
            }
        }
    }
    printf("Dead cells: %d\n", deadCount);
}

int main() {
    init();
    int generation = 0;
    while (1) {
        printGrid();
        nextGeneration();
        generation++;
        if (generation == 100) break;
        usleep(100000);
    }
    return 0;
}