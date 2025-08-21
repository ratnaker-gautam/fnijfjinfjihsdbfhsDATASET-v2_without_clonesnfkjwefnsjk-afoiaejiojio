//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
// Watson, I believe we have a percolation problem!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN_PROBABILITY 0.5

typedef struct {
    bool isOpen;
    bool isPercolated;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].isOpen = (rand() % 100) < OPEN_PROBABILITY * 100;
            grid[i][j].isPercolated = false;
        }
    }
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j].isOpen ? '#' : '.');
        }
        printf("\n");
    }
}

bool isPercolated(int i, int j) {
    if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
        return false;
    }

    if (grid[i][j].isPercolated) {
        return true;
    }

    if (!grid[i][j].isOpen) {
        return false;
    }

    grid[i][j].isPercolated = true;

    return isPercolated(i - 1, j) || isPercolated(i + 1, j) || isPercolated(i, j - 1) || isPercolated(i, j + 1);
}

int main() {
    srand(time(NULL));

    initializeGrid();
    printGrid();

    printf("Watson, the grid is initialized.\n");

    bool isAnyPathPercolated = false;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (isPercolated(i, 0)) {
            isAnyPathPercolated = true;
            break;
        }
    }

    if (isAnyPathPercolated) {
        printf("Elementary, my dear Watson! There is at least one path from the top to the bottom of the grid.\n");
    } else {
        printf("Alas, Watson, it appears that there is no path from the top to the bottom of the grid.\n");
    }

    return 0;
}