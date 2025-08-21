//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define ROW 10
#define COL 10

typedef struct Cell {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

Cell cellDetails[ROW][COL];

bool isValid(int row, int col) {
    return (row >= 0) && (col >= 0) && (row < ROW) && (col < COL);
}

bool isDestination(int row, int col, int destRow, int destCol) {
    return (row == destRow) && (col == destCol);
}

double calculateH(int row, int col, int destRow, int destCol) {
    return ((double)sqrt((row - destRow) * (row - destRow) + (col - destCol) * (col - destCol)));
}

void tracePath(int destRow, int destCol) {
    printf("Path to destination:\n");
    int row = destRow;
    int col = destCol;

    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("-> (%d, %d)\n", row, col);
}

void aStar(int grid[ROW][COL], int srcRow, int srcCol, int destRow, int destCol) {
    if (isDestination(srcRow, srcCol, destRow, destCol)) {
        printf("Starting point is the destination.\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    int i = srcRow, j = srcCol;
    cellDetails[i][j].f = 0.0;
    cellDetails[i][j].g = 0.0;
    cellDetails[i][j].h = 0.0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    int openList[ROW * COL][2];
    int openListSize = 0;
    openList[openListSize][0] = i;
    openList[openListSize][1] = j;
    openListSize++;

    while (openListSize > 0) {
        int minIndex = 0;
        for (int k = 1; k < openListSize; k++) {
            if (cellDetails[openList[k][0]][openList[k][1]].f < cellDetails[openList[minIndex][0]][openList[minIndex][1]].f) {
                minIndex = k;
            }
        }

        i = openList[minIndex][0];
        j = openList[minIndex][1];

        openList[minIndex][0] = openList[openListSize - 1][0];
        openList[minIndex][1] = openList[openListSize - 1][1];
        openListSize--;

        closedList[i][j] = true;

        for (int newRow = i - 1; newRow <= i + 1; newRow++) {
            for (int newCol = j - 1; newCol <= j + 1; newCol++) {
                if (isValid(newRow, newCol) && !closedList[newRow][newCol] && grid[newRow][newCol] == 0) {
                    double gNew = cellDetails[i][j].g + 1.0;
                    double hNew = calculateH(newRow, newCol, destRow, destCol);
                    double fNew = gNew + hNew;

                    if (cellDetails[newRow][newCol].f == INT_MAX || cellDetails[newRow][newCol].f > fNew) {
                        cellDetails[newRow][newCol].f = fNew;
                        cellDetails[newRow][newCol].g = gNew;
                        cellDetails[newRow][newCol].h = hNew;
                        cellDetails[newRow][newCol].parent_i = i;
                        cellDetails[newRow][newCol].parent_j = j;

                        bool notInOpenList = true;
                        for (int k = 0; k < openListSize; k++) {
                            if (openList[k][0] == newRow && openList[k][1] == newCol) {
                                notInOpenList = false;
                                break;
                            }
                        }
                        if (notInOpenList) {
                            openList[openListSize][0] = newRow;
                            openList[openListSize][1] = newCol;
                            openListSize++;
                        }
                    }
                }
            }
        }

        if (isDestination(i, j, destRow, destCol)) {
            printf("Path found!\n");
            tracePath(destRow, destCol);
            return;
        }
    }

    printf("No path found.\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 1, 0}
    };

    int srcRow = 0, srcCol = 0;
    int destRow = 9, destCol = 9;

    aStar(grid, srcRow, srcCol, destRow, destCol);
    return 0;
}