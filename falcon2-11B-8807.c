//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define EMPTY 0
#define WALL 1

int rows = MAX_ROWS;
int cols = MAX_COLS;
int maze[MAX_ROWS][MAX_COLS];

int findPath(int startRow, int startCol, int endRow, int endCol) {
    int openSet[rows][cols];
    int closedSet[rows][cols];
    int currentRow = startRow;
    int currentCol = startCol;
    int goalRow = endRow;
    int goalCol = endCol;

    int found = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            openSet[i][j] = -1;
            closedSet[i][j] = -1;
        }
    }

    openSet[startRow][startCol] = 0;
    closedSet[startRow][startCol] = -1;

    int pathCost = 0;

    while (found == 0) {
        int minCost = 10000;
        int minIndex = -1;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (openSet[i][j]!= -1 && maze[i][j] == EMPTY) {
                    int cost = pathCost + 1;
                    if (maze[i][j] == goalRow && maze[i][j] == goalCol) {
                        found = 1;
                        break;
                    }
                    if (cost < minCost) {
                        minCost = cost;
                        minIndex = i * cols + j;
                    }
                }
            }
        }

        int currentIndex = minIndex;
        currentRow = currentIndex / cols;
        currentCol = currentIndex % cols;

        openSet[currentRow][currentCol] = -1;
        closedSet[currentRow][currentCol] = 0;

        maze[currentRow][currentCol] = WALL;
        pathCost++;

        if (currentRow == goalRow && currentCol == goalCol) {
            break;
        }
    }

    int path[100];
    int current = endRow * cols + endCol;

    while (current!= startRow * cols + startCol) {
        path[pathCost] = maze[current / cols][current % cols];
        current = closedSet[current / cols][current % cols];
        pathCost++;
    }

    path[pathCost] = EMPTY;
    pathCost++;

    printf("Path found!\n");
    printf("Path cost: %d\n", pathCost);
    for (int i = 0; i < pathCost; i++) {
        if (path[i] == WALL) {
            printf("W\n");
        } else {
            printf("%d ", path[i]);
        }
    }
    printf("\n");

    return pathCost;
}

int main() {
    int startRow = 0;
    int startCol = 0;
    int endRow = rows - 1;
    int endCol = cols - 1;

    int result = findPath(startRow, startCol, endRow, endCol);

    printf("Result: %d\n", result);

    return 0;
}