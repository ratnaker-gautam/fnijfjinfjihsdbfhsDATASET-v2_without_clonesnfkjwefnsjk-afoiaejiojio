//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to find the shortest path between two points using A* search algorithm
int findShortestPath(int grid[50][50], int startX, int startY, int endX, int endY) {
    int x, y;
    int g[50][50];
    int h[50][50];
    int f[50][50];
    int bestF;
    int i, j;
    int numCells;
    int goalReached;

    // Initialize the grid
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            g[i][j] = 0;
            h[i][j] = 0;
            f[i][j] = 0;
        }
    }

    // Set the start and end positions
    g[startX][startY] = 0;
    h[startX][startY] = 0;
    f[startX][startY] = 0;

    numCells = 0;
    goalReached = 0;

    // Start the A* search algorithm
    do {
        // Find the cell with the lowest F value
        bestF = 1000000;
        for (i = 0; i < 50; i++) {
            for (j = 0; j < 50; j++) {
                if (f[i][j] < bestF) {
                    bestF = f[i][j];
                    x = i;
                    y = j;
                }
            }
        }

        // Update the F, G, and H values of the neighboring cells
        for (i = 0; i < 4; i++) {
            if ((x + i) < 50 && (x + i) >= 0 && (y + i) < 50 && (y + i) >= 0) {
                if (g[x + i][y + i] == 0 && h[x + i][y + i] == 0) {
                    if (x + i == endX && y + i == endY) {
                        goalReached = 1;
                        break;
                    }

                    if (x + i == startX || y + i == startY) {
                        g[x + i][y + i] = g[x][y] + 1;
                        h[x + i][y + i] = (x + i - x) * (x + i - x) + (y + i - y) * (y + i - y);
                        f[x + i][y + i] = g[x + i][y + i] + h[x + i][y + i];
                    }
                }
            }
        }

        // Mark the current cell as visited
        f[x][y] = 1000000;

        // Update the number of cells visited
        numCells++;
    } while (numCells < 50 && goalReached == 0);

    if (numCells < 50 && goalReached == 1) {
        printf("Found the shortest path! (Visited %d cells)\n", numCells);

        // Print the shortest path
        printf("Path: ");
        for (i = startX; i <= endX; i++) {
            for (j = startY; j <= endY; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No path found.\n");
    }

    return numCells;
}

int main() {
    int grid[50][50] = {
        {0, 1, 1, 1, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 1, 1},
        {0, 1, 1, 1, 0}
    };
    int startX = 1;
    int startY = 1;
    int endX = 5;
    int endY = 5;

    int numCells = findShortestPath(grid, startX, startY, endX, endY);

    return 0;
}