//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define N 5 // Size of the grid

typedef struct {
    int row;
    int col;
} Point;

int grid[N][N] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

bool isSafe(int row, int col) {
    return (row >= 0 && row < N && col >= 0 && col < N && grid[row][col] == 0);
}

void printPath(Point path[], int pathIndex) {
    printf("Path:\n");
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d) ", path[i].row, path[i].col);
    }
    printf("\n");
}

bool findPath(Point src, Point dest, Point path[], int pathIndex) {
    if (src.row == dest.row && src.col == dest.col) {
        path[pathIndex] = src;
        printPath(path, pathIndex);
        return true;
    }
    
    if (isSafe(src.row, src.col)) {
        path[pathIndex] = src;

        // Move right
        if (findPath((Point){src.row, src.col + 1}, dest, path, pathIndex + 1)) {
            return true;
        }

        // Move down
        if (findPath((Point){src.row + 1, src.col}, dest, path, pathIndex + 1)) {
            return true;
        }

        // Move left
        if (findPath((Point){src.row, src.col - 1}, dest, path, pathIndex + 1)) {
            return true;
        }

        // Move up
        if (findPath((Point){src.row - 1, src.col}, dest, path, pathIndex + 1)) {
            return true;
        }        
    }
    return false;
}

int main() {
    Point src = {0, 0}; // Starting point (0, 0)
    Point dest = {4, 4}; // Destination point (4, 4)
    Point path[N * N]; // Array to store the path

    if (!findPath(src, dest, path, 0)) {
        printf("No path found!\n");
    }

    return 0;
}