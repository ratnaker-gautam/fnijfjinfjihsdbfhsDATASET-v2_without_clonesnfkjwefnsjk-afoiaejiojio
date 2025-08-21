//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20 // Grid size
#define OPEN 1
#define BLOCKED 0
#define PERCOLATE 1
#define NO_PERCOLATE 0

typedef struct {
    int grid[N][N];
    int visited[N][N];
    int percolates;
} PercolationSimulator;

void initializeGrid(PercolationSimulator *simulator) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            simulator->grid[i][j] = (rand() % 2); // Randomly assign OPEN or BLOCKED
            simulator->visited[i][j] = 0; // Reset visited
        }
    }
    simulator->percolates = NO_PERCOLATE;
}

void printGrid(PercolationSimulator *simulator) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (simulator->grid[i][j] == OPEN) {
                printf("O "); // Represent OPEN cell
            } else {
                printf("X "); // Represent BLOCKED cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(PercolationSimulator *simulator, int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && 
            simulator->grid[x][y] == OPEN && 
            !simulator->visited[x][y]);
}

void dfs(PercolationSimulator *simulator, int x, int y) {
    if (x == N - 1) {
        simulator->percolates = PERCOLATE; // Reached the last row
        return;
    }
    
    simulator->visited[x][y] = 1; // Mark as visited

    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // Right, Down, Left, Up
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (isSafe(simulator, newX, newY)) {
            dfs(simulator, newX, newY);
        }
    }
}

void checkPercolation(PercolationSimulator *simulator) {
    for (int j = 0; j < N; j++) {
        if (simulator->grid[0][j] == OPEN && !simulator->visited[0][j]) {
            dfs(simulator, 0, j); // Start DFS from the first row
        }
    }
}

void releaseResources(PercolationSimulator *simulator) {
    // Placeholder for potential future data releases
    // Not necessary for this simple struct but may be useful if more complex.
}

int main() {
    srand(time(0)); // Seed random number generation
    PercolationSimulator simulator;

    printf("Percolation Simulator\n");
    printf("====================\n");

    initializeGrid(&simulator);
    printGrid(&simulator);

    checkPercolation(&simulator);

    if (simulator.percolates == PERCOLATE) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    releaseResources(&simulator); // Clean up if necessary
    return 0;
}