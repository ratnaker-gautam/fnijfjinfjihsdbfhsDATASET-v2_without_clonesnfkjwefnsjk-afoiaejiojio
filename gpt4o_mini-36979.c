//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PER_COL_ROWS 30
#define PER_COL_COLS 30
#define EMPTY ' '
#define BLOCKED '#'
#define OPEN '.'
#define SOURCE 'S'

// Structure to represent a cell
typedef struct {
    int x;
    int y;
} Cell;

// Percolation Class
typedef struct {
    char grid[PER_COL_ROWS][PER_COL_COLS];
    int percolates;
    int sourceX;
    int sourceY;
} Percolation;

// Function Prototypes
void initializeGrid(Percolation *p);
void printGrid(Percolation *p);
void randomFill(Percolation *p);
void percolate(Percolation *p);
void dfs(Percolation *p, int x, int y);
int isInsideGrid(int x, int y);

int main() {
    srand(time(NULL)); // Seed with current time

    Percolation p;
    initializeGrid(&p);
    randomFill(&p);
    p.sourceX = 0; // Source at the top
    p.sourceY = rand() % PER_COL_COLS; // Randomly select starting x location
    p.grid[p.sourceX][p.sourceY] = SOURCE;

    printf("Initial Configuration:\n");
    printGrid(&p);

    printf("Running Percolation...\n");
    percolate(&p);

    if (p.percolates) {
        printf("Water percolates to the bottom!\n");
    } else {
        printf("Water does not reach the bottom.\n");
    }

    printGrid(&p);
    return 0;
}

// Function to initialize the grid
void initializeGrid(Percolation *p) {
    for (int i = 0; i < PER_COL_ROWS; ++i) {
        for (int j = 0; j < PER_COL_COLS; ++j) {
            p->grid[i][j] = EMPTY;
        }
    }
    p->percolates = 0;
}

// Function to print the grid
void printGrid(Percolation *p) {
    for (int i = 0; i < PER_COL_ROWS; ++i) {
        for (int j = 0; j < PER_COL_COLS; ++j) {
            printf("%c", p->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to randomly fill the grid with blocked cells
void randomFill(Percolation *p) {
    for (int i = 0; i < PER_COL_ROWS; ++i) {
        for (int j = 0; j < PER_COL_COLS; ++j) {
            if (rand() % 10 < 3) { // 30% chance to block the cell
                p->grid[i][j] = BLOCKED;
            } else {
                p->grid[i][j] = OPEN;
            }
        }
    }
}

// Percolation function to initiate the DFS
void percolate(Percolation *p) {
    dfs(p, p->sourceX, p->sourceY);

    // Check if any cell in the last row is open
    for (int j = 0; j < PER_COL_COLS; ++j) {
        if (p->grid[PER_COL_ROWS - 1][j] == OPEN) {
            p->percolates = 1;
            break;
        }
    }
}

// Depth-first search to simulate water flow
void dfs(Percolation *p, int x, int y) {
    if (!isInsideGrid(x, y) || p->grid[x][y] != OPEN) {
        return;
    }
    
    // Mark the cell as filled
    p->grid[x][y] = OPEN;

    // Explore all four possible directions
    dfs(p, x + 1, y); // Down
    dfs(p, x - 1, y); // Up
    dfs(p, x, y + 1); // Right
    dfs(p, x, y - 1); // Left
}

// Check if the given coordinates are within the grid
int isInsideGrid(int x, int y) {
    return (x >= 0 && x < PER_COL_ROWS && y >= 0 && y < PER_COL_COLS);
}