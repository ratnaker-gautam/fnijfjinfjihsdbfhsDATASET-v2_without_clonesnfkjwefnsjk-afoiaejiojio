//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define INF 1000000

// This function checks if a cell is in the boundary of the grid
bool isValid(int row, int col, int rows, int cols) {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

// This function calculates the heuristic value for a cell
int heuristic(int row, int col, int goalRow, int goalCol, int rows, int cols) {
    return abs(row - goalRow) + abs(col - goalCol);
}

// This function returns the set of neighbors for a given cell
void getNeighbors(int row, int col, int rows, int cols, int neighbors[MAX_ROWS][MAX_COLS]) {
    // North
    if (row > 0 && isValid(row - 1, col, rows, cols)) {
        neighbors[row - 1][col] = 1;
    }
    // South
    if (row < rows - 1 && isValid(row + 1, col, rows, cols)) {
        neighbors[row + 1][col] = 1;
    }
    // West
    if (col > 0 && isValid(row, col - 1, rows, cols)) {
        neighbors[row][col - 1] = 1;
    }
    // East
    if (col < cols - 1 && isValid(row, col + 1, rows, cols)) {
        neighbors[row][col + 1] = 1;
    }
}

// This function performs the A* pathfinding algorithm
void aStarPathfinding(int startRow, int startCol, int goalRow, int goalCol, int rows, int cols, int neighbors[MAX_ROWS][MAX_COLS]) {
    int startRowIndex = startRow * cols + startCol;
    int startColIndex = startCol * cols + startRow;
    int goalRowIndex = goalRow * cols + goalCol;
    int goalColIndex = goalCol * cols + goalRow;
    int visited[MAX_ROWS][MAX_COLS] = {0};
    int cost[MAX_ROWS][MAX_COLS] = {0};
    int parent[MAX_ROWS][MAX_COLS] = {0};
    int previousRow = startRow;
    int previousCol = startCol;
    int currentRow = startRow;
    int currentCol = startCol;
    int currentCost = 0;
    int gScore[MAX_ROWS][MAX_COLS] = {0};
    int fScore[MAX_ROWS][MAX_COLS] = {0};
    int openSet[MAX_ROWS][MAX_COLS] = {0};
    int closedSet[MAX_ROWS][MAX_COLS] = {0};

    // Initialize the openSet and closedSet arrays
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            openSet[i][j] = INF;
            closedSet[i][j] = -1;
        }
    }

    // Add the start cell to the openSet with a cost of 0
    openSet[startRowIndex][startColIndex] = 0;

    // Initialize the parent, cost, and gScore arrays
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            parent[i][j] = -1;
            cost[i][j] = INF;
            gScore[i][j] = INF;
            fScore[i][j] = INF;
        }
    }

    // Loop until the openSet is empty
    while (true) {
        // Find the cell with the lowest fScore in the openSet
        int minRowIndex = -1;
        int minColIndex = -1;
        int minFScore = INF;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (openSet[i][j] < minFScore) {
                    minRowIndex = i;
                    minColIndex = j;
                    minFScore = openSet[i][j];
                }
            }
        }

        // If the goal cell is found, return the path
        if (minRowIndex == goalRowIndex && minColIndex == goalColIndex) {
            printf("Goal cell (%d, %d) found\n", minRowIndex, minColIndex);
            printf("Path: ");
            int currentCellRow = previousRow;
            int currentCellCol = previousCol;
            while (currentCellRow!= startRowIndex || currentCellCol!= startColIndex) {
                printf("%d, ", currentCellRow);
                currentCellRow = parent[currentCellRow][currentCellCol];
                currentCellCol = parent[currentCellRow][currentCellCol];
            }
            printf("%d, %d\n", currentCellRow, currentCellCol);
            break;
        }

        // Add the current cell to the closedSet
        closedSet[minRowIndex][minColIndex] = 1;

        // For each neighbor of the current cell, check if it is valid and not visited
        for (int i = 0; i < 4; i++) {
            int neighborRowIndex = minRowIndex + (i / 2);
            int neighborColIndex = minColIndex + (i % 2);
            if (isValid(neighborRowIndex, neighborColIndex, rows, cols) &&!closedSet[neighborRowIndex][neighborColIndex] && openSet[neighborRowIndex][neighborColIndex] > cost[minRowIndex][minColIndex] + 1) {
                int neighborRowIndex = neighborRowIndex * cols + neighborColIndex;
                int neighborColIndex = neighborColIndex * cols + neighborRowIndex;

                // Calculate the gScore for the neighbor
                gScore[neighborRowIndex][neighborColIndex] = gScore[minRowIndex][minColIndex] + 1;

                // Calculate the fScore for the neighbor
                fScore[neighborRowIndex][neighborColIndex] = gScore[neighborRowIndex][neighborColIndex] + heuristic(neighborRowIndex, neighborColIndex, goalRowIndex, goalColIndex, rows, cols);

                // Check if the neighbor is in the openSet and update its cost and fScore if necessary
                if (openSet[neighborRowIndex][neighborColIndex] >= fScore[neighborRowIndex][neighborColIndex]) {
                    cost[neighborRowIndex][neighborColIndex] = currentCost + 1;
                    openSet[neighborRowIndex][neighborColIndex] = fScore[neighborRowIndex][neighborColIndex];
                    previousRow = minRowIndex;
                    previousCol = minColIndex;
                    currentRow = neighborRowIndex;
                    currentCol = neighborColIndex;
                    currentCost = cost[neighborRowIndex][neighborColIndex];
                    break;
                }
            }
        }

        // If no neighbor was found, remove the current cell from the openSet
        if (currentRow == minRowIndex && currentCol == minColIndex) {
            openSet[minRowIndex][minColIndex] = INF;
        }
    }
}

int main() {
    int rows = MAX_ROWS;
    int cols = MAX_COLS;
    int neighbors[MAX_ROWS][MAX_COLS] = {0};
    aStarPathfinding(0, 0, rows - 1, cols - 1, rows, cols, neighbors);
    return 0;
}