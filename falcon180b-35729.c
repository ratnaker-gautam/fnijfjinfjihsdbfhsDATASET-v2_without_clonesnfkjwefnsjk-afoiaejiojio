//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 10
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int liveNeighbors;
    int x;
    int y;
} Cell;

Cell grid[BOARD_SIZE];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        grid[i].liveNeighbors = 0;
        grid[i].x = rand() % WIDTH;
        grid[i].y = rand() % HEIGHT;
    }
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (grid[i].liveNeighbors == 0) {
            printf(" ");
        } else {
            printf("*");
        }
    }
    printf("\n");
}

void countLiveNeighbors(Cell cell) {
    int count = 0;
    for (int x = cell.x - 1; x <= cell.x + 1; x++) {
        for (int y = cell.y - 1; y <= cell.y + 1; y++) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                if (grid[x + y * WIDTH].liveNeighbors == 1) {
                    count++;
                }
            }
        }
    }
    cell.liveNeighbors = count;
}

void nextGeneration() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        countLiveNeighbors(grid[i]);
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (grid[i].liveNeighbors == 0 || grid[i].liveNeighbors == 4) {
            grid[i].liveNeighbors = 0;
        } else if (grid[i].liveNeighbors == 1 || grid[i].liveNeighbors == 3) {
            grid[i].liveNeighbors = 1;
        } else {
            grid[i].liveNeighbors = 0;
        }
    }
}

int main() {
    initBoard();
    int generation = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generation++;
        if (generation == 10) {
            break;
        }
    }
    return 0;
}