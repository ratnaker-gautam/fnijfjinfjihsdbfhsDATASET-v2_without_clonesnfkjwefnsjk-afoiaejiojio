//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 20
#define THRESHOLD 0.6
#define EMPTY '.'
#define FILLED '#'
#define PERCOLATING 'P'

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = (rand() / (double)RAND_MAX < THRESHOLD) ? EMPTY : FILLED;
            pg->visited[i][j] = false;
        }
    }
}

void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(pg->grid[i][j]);
        }
        putchar('\n');
    }
}

bool inBounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

void resetVisited(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->visited[i][j] = false;
        }
    }
}

bool dfs(PercolationGrid *pg, int x, int y) {
    if (!inBounds(x, y) || pg->grid[x][y] == FILLED || pg->visited[x][y]) {
        return false;
    }
    
    pg->visited[x][y] = true;

    // Check if reached bottom row
    if (x == GRID_SIZE - 1) {
        return true;
    }

    // Move in all four directions
    return dfs(pg, x + 1, y)  // down
           || dfs(pg, x - 1, y) // up
           || dfs(pg, x, y + 1) // right
           || dfs(pg, x, y - 1); // left
}

bool percolates(PercolationGrid *pg) {
    for (int j = 0; j < GRID_SIZE; j++) {
        resetVisited(pg);
        if (dfs(pg, 0, j)) {
            return true;
        }
    }
    return false;
}

void markPercolatingPath(PercolationGrid *pg) {
    for (int j = 0; j < GRID_SIZE; j++) {
        resetVisited(pg);
        if (dfs(pg, 0, j)) {
            int x = 0, y = j;
            while (x < GRID_SIZE) {
                pg->grid[x][y] = PERCOLATING;

                // Move down
                if (inBounds(x + 1, y) && pg->grid[x + 1][y] == EMPTY && !pg->visited[x + 1][y]) {
                    x++;
                } else if (inBounds(x, y + 1) && pg->grid[x][y + 1] == EMPTY && !pg->visited[x][y + 1]) {
                    y++;
                } else if (inBounds(x, y - 1) && pg->grid[x][y - 1] == EMPTY && !pg->visited[x][y - 1]) {
                    y--;
                } else {
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    PercolationGrid pg;

    initializeGrid(&pg);
    printf("Initial Grid:\n");
    printGrid(&pg);

    if (percolates(&pg)) {
        printf("The grid percolates!\n");
        markPercolatingPath(&pg);
    } else {
        printf("The grid does not percolate.\n");
    }

    printf("\nFinal Grid:\n");
    printGrid(&pg);

    return 0;
}