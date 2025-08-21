//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

// A structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

// Function declarations
bool isSafe(int row, int col);
double calculateH(int row, int col, int destRow, int destCol);
void aStar(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol);
void printPath(Cell cellDetails[ROW][COL], int destRow, int destCol);

// Main function
int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1, 1, 1, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 1, 0, 0, 0, 0, 0},
        {1, 1, 0, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}
    };

    int startRow = 0, startCol = 0; // Starting cell
    int destRow = 9, destCol = 9; // Destination cell

    aStar(grid, startRow, startCol, destRow, destCol);

    return 0;
}

bool isSafe(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

double calculateH(int row, int col, int destRow, int destCol) {
    return sqrt((row - destRow) * (row - destRow) + (col - destCol) * (col - destCol));
}

void aStar(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol) {
    bool closedList[ROW][COL] = {false};
    Cell cellDetails[ROW][COL];

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = HUGE_VAL;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    cellDetails[startRow][startCol].f = 0.0;
    cellDetails[startRow][startCol].g = 0.0;
    cellDetails[startRow][startCol].h = 0.0;

    int openList[ROW * COL][2];
    int openListSize = 0;
    openList[openListSize][0] = startRow;
    openList[openListSize][1] = startCol;
    openListSize++;

    while (openListSize > 0) {
        int curIndex = -1; 
        double minF = HUGE_VAL;

        for (int i = 0; i < openListSize; i++) {
            int r = openList[i][0];
            int c = openList[i][1];
            if (cellDetails[r][c].f < minF) {
                minF = cellDetails[r][c].f;
                curIndex = i;
            }
        }

        int currentRow = openList[curIndex][0];
        int currentCol = openList[curIndex][1];

        if (currentRow == destRow && currentCol == destCol) {
            printPath(cellDetails, destRow, destCol);
            return;
        }

        openList[curIndex][0] = openList[openListSize - 1][0];
        openList[curIndex][1] = openList[openListSize - 1][1];
        openListSize--;
        
        closedList[currentRow][currentCol] = true;

        int rowOffsets[] = { -1, 0, 0, 1 }; // Up, Left, Right, Down
        int colOffsets[] = { 0, -1, 1, 0 };

        for (int i = 0; i < 4; i++) {
            int nextRow = currentRow + rowOffsets[i];
            int nextCol = currentCol + colOffsets[i];

            if (isSafe(nextRow, nextCol) && grid[nextRow][nextCol] == 0 && !closedList[nextRow][nextCol]) {
                double gNew = cellDetails[currentRow][currentCol].g + 1;
                double hNew = calculateH(nextRow, nextCol, destRow, destCol);
                double fNew = gNew + hNew;

                if (cellDetails[nextRow][nextCol].f == HUGE_VAL || cellDetails[nextRow][nextCol].f > fNew) {
                    cellDetails[nextRow][nextCol].f = fNew;
                    cellDetails[nextRow][nextCol].g = gNew;
                    cellDetails[nextRow][nextCol].h = hNew;
                    cellDetails[nextRow][nextCol].parent_i = currentRow;
                    cellDetails[nextRow][nextCol].parent_j = currentCol;

                    bool alreadyInOpenList = false;
                    for (int j = 0; j < openListSize; j++) {
                        if (openList[j][0] == nextRow && openList[j][1] == nextCol) {
                            alreadyInOpenList = true;
                            break;
                        }
                    }

                    if (!alreadyInOpenList) {
                        openList[openListSize][0] = nextRow;
                        openList[openListSize][1] = nextCol;
                        openListSize++;
                    }
                }
            }
        }
    }

    printf("Destination not reachable.\n");
}

void printPath(Cell cellDetails[ROW][COL], int destRow, int destCol) {
    printf("The path is: \n");
    int row = destRow;
    int col = destCol;

    while (!(cellDetails[row][col].parent_i == -1 && cellDetails[row][col].parent_j == -1)) {
        printf("(%d, %d) <- ", row, col);
        int tempRow = cellDetails[row][col].parent_i;
        col = cellDetails[row][col].parent_j;
        row = tempRow;
    }
    printf("(%d, %d)\n", row, col);
}