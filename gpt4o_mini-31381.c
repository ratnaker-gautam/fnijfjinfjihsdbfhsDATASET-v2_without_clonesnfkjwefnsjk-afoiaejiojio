//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define ROW 9
#define COL 10

// Structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

int grid[ROW][COL] = {
    { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 },
    { 1, 1, 0, 1, 1, 0, 1, 1, 1, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 },
    { 0, 1, 0, 1, 1, 1, 0, 1, 1, 0 },
    { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 0, 1 },
    { 1, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
    { 0, 0, 0, 1, 1, 0, 1, 1, 0, 1 },
    { 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 }
};

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

bool isDestination(int row, int col, int destRow, int destCol) {
    return row == destRow && col == destCol;
}

double calculateHValue(int row, int col, int destRow, int destCol) {
    return ((double)abs(row - destRow) + (double)abs(col - destCol));
}

void tracePath(Cell cellDetails[][COL], int destRow, int destCol) {
    printf("The path is: ");
    int row = destRow;
    int col = destCol;

    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf("-> [%d, %d] ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }

    printf("-> [%d, %d]\n", row, col);
}

void aStarSearch(int startRow, int startCol, int destRow, int destCol) {
    if (isDestination(startRow, startCol, destRow, destCol)) {
        printf("We are already at the destination\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    Cell cellDetails[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    cellDetails[startRow][startCol].f = 0.0;
    cellDetails[startRow][startCol].g = 0.0;
    cellDetails[startRow][startCol].h = 0.0;
    cellDetails[startRow][startCol].parent_i = startRow;
    cellDetails[startRow][startCol].parent_j = startCol;

    // Initialize open list
    bool openList[ROW][COL];
    memset(openList, false, sizeof(openList));

    openList[startRow][startCol] = true;

    int i, j;
    int row, col;

    while (true) {
        // Find the node with the lowest f value in the open list
        double min = INT_MAX;
        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (openList[i][j] && cellDetails[i][j].f < min) {
                    min = cellDetails[i][j].f;
                    row = i;
                    col = j;
                }
            }
        }

        // If there's no valid node, exit
        if (min == INT_MAX) {
            printf("No path exists\n");
            return;
        }

        // Remove the node from open list and add to closed list
        openList[row][col] = false;
        closedList[row][col] = true;

        // Check if it reached destination
        if (isDestination(row, col, destRow, destCol)) {
            tracePath(cellDetails, destRow, destCol);
            return;
        }

        // Loop through neighbour nodes
        for (i = -1; i <= 1; i++) {
            for (j = -1; j <= 1; j++) {
                if (abs(i) + abs(j) == 1) { // Only consider straight movements
                    int adjRow = row + i;
                    int adjCol = col + j;

                    if (isValid(adjRow, adjCol)) {
                        if (grid[adjRow][adjCol] == 0 && !closedList[adjRow][adjCol]) {
                            double g_New = cellDetails[row][col].g + 1.0;
                            double h_New = calculateHValue(adjRow, adjCol, destRow, destCol);
                            double f_New = g_New + h_New;

                            if (cellDetails[adjRow][adjCol].f == INT_MAX || cellDetails[adjRow][adjCol].f > f_New) {
                                cellDetails[adjRow][adjCol].f = f_New;
                                cellDetails[adjRow][adjCol].g = g_New;
                                cellDetails[adjRow][adjCol].h = h_New;
                                cellDetails[adjRow][adjCol].parent_i = row;
                                cellDetails[adjRow][adjCol].parent_j = col;

                                if (!openList[adjRow][adjCol]) {
                                    openList[adjRow][adjCol] = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    clock_t start, end;
    int startRow = 0, startCol = 0;
    int destRow = 8, destCol = 9;

    start = clock();
    aStarSearch(startRow, startCol, destRow, destCol);
    end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);
    return 0;
}