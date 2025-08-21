//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define ROW 9
#define COL 10

typedef struct {
    int parent_i, parent_j;
    int f, g, h;
} Cell;

int isSafe(int row, int col, int grid[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 0);
}

int calculateH(int row, int col, int dest_row, int dest_col) {
    return abs(row - dest_row) + abs(col - dest_col);
}

void aStar(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol) {
    if (!isSafe(startRow, startCol, grid) || !isSafe(destRow, destCol, grid)) {
        printf("Start or destination is not valid or is blocked.\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    Cell cellDetails[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = INT_MAX;

    cellDetails[startRow][startCol].f = 0;
    cellDetails[startRow][startCol].g = 0;
    cellDetails[startRow][startCol].h = 0;
    cellDetails[startRow][startCol].parent_i = startRow;
    cellDetails[startRow][startCol].parent_j = startCol;

    int openList[ROW * COL][2]; // stores indexes of open cells
    int openListSize = 0;
    openList[openListSize][0] = startRow;
    openList[openListSize][1] = startCol;
    openListSize++;

    while (openListSize > 0) {
        int minIdx = 0;
        for (int i = 1; i < openListSize; i++) {
            if (cellDetails[openList[i][0]][openList[i][1]].f < cellDetails[openList[minIdx][0]][openList[minIdx][1]].f) {
                minIdx = i;
            }
        }

        int currRow = openList[minIdx][0];
        int currCol = openList[minIdx][1];
        openList[minIdx][0] = openList[openListSize - 1][0];
        openList[minIdx][1] = openList[openListSize - 1][1];
        openListSize--;

        closedList[currRow][currCol] = true;

        if (currRow == destRow && currCol == destCol) {
            printf("Path found:\n");
            int pathRow = currRow, pathCol = currCol;
            while (!(pathRow == startRow && pathCol == startCol)) {
                printf("(%d, %d) <- ", pathRow, pathCol);
                int tempRow = cellDetails[pathRow][pathCol].parent_i;
                int tempCol = cellDetails[pathRow][pathCol].parent_j;
                pathRow = tempRow;
                pathCol = tempCol;
            }
            printf("(%d, %d)\n", startRow, startCol);
            return;
        }

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int newRow = currRow + i;
                int newCol = currCol + j;

                if (isSafe(newRow, newCol, grid) && !closedList[newRow][newCol]) {
                    int gNew = cellDetails[currRow][currCol].g + ((i == 0 || j == 0) ? 10 : 14);
                    int hNew = calculateH(newRow, newCol, destRow, destCol);
                    int fNew = gNew + hNew;

                    if (cellDetails[newRow][newCol].f == INT_MAX || cellDetails[newRow][newCol].f > fNew) {
                        cellDetails[newRow][newCol].f = fNew;
                        cellDetails[newRow][newCol].g = gNew;
                        cellDetails[newRow][newCol].h = hNew;
                        cellDetails[newRow][newCol].parent_i = currRow;
                        cellDetails[newRow][newCol].parent_j = currCol;

                        bool foundInOpenList = false;
                        for (int k = 0; k < openListSize; k++) {
                            if (openList[k][0] == newRow && openList[k][1] == newCol) {
                                foundInOpenList = true;
                                break;
                            }
                        }
                        if (!foundInOpenList) {
                            openList[openListSize][0] = newRow;
                            openList[openListSize][1] = newCol;
                            openListSize++;
                        }
                    }
                }
            }
        }
    }

    printf("Path not found\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 1, 1, 1, 0},
        {0, 1, 1, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0}
    };

    int startRow = 0, startCol = 0; // Starting position
    int destRow = 8, destCol = 9; // Destination position

    aStar(grid, startRow, startCol, destRow, destCol);

    return 0;
}