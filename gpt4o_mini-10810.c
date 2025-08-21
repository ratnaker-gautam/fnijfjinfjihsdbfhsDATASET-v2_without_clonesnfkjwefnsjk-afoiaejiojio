//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 5
#define COL 5

// Structure to hold the coordinates of the cell and its cost
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

// A structure to hold the position of the lovers
typedef struct {
    int x, y;
} LoverPosition;

int romanticWorld[ROW][COL] = {
    {0, 1, 1, 1, 0},
    {0, 0, 0, 1, 0},
    {1, 0, 1, 0, 0},
    {0, 0, 0, 1, 1},
    {0, 1, 0, 0, 0}
};

LoverPosition loversPath[ROW * COL]; // To store the lover's path
int pathIndex = 0;

// Function to check if a cell is valid (within bounds and not a wall)
bool isCellValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && romanticWorld[row][col] == 0);
}

// Heuristic function - using Manhattan distance for the romance
double calculateH(int row, int col, LoverPosition target) {
    return fabs(row - target.x) + fabs(col - target.y);
}

// To find the A* path
void aStarPathfinding(LoverPosition start, LoverPosition target) {
    if (!isCellValid(start.x, start.y) || !isCellValid(target.x, target.y)) {
        printf("Hearts cannot begin their journey from or to blocked paths!\n");
        return;
    }

    Cell cellDetails[ROW][COL];
    bool closedList[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = 0;
            closedList[i][j] = false;
        }
    }

    int openList[ROW * COL][2];
    int openCount = 0;
    openList[openCount][0] = start.x;
    openList[openCount][1] = start.y;
    openCount++;

    cellDetails[start.x][start.y].g = 0;
    cellDetails[start.x][start.y].h = calculateH(start.x, start.y, target);
    cellDetails[start.x][start.y].f = cellDetails[start.x][start.y].g + cellDetails[start.x][start.y].h;

    while (openCount > 0) {
        int currentIndex = -1;
        double minF = INFINITY;
        for (int i = 0; i < openCount; i++) {
            int currentRow = openList[i][0];
            int currentCol = openList[i][1];
            if (cellDetails[currentRow][currentCol].f < minF) {
                minF = cellDetails[currentRow][currentCol].f;
                currentIndex = i;
            }
        }

        if (currentIndex == -1) break;

        int currentRow = openList[currentIndex][0];
        int currentCol = openList[currentIndex][1];

        // If the target is reached
        if (currentRow == target.x && currentCol == target.y) {
            printf("Lovers found their path through the maze of hearts:\n");
            while (!(currentRow == start.x && currentCol == start.y)) {
                loversPath[pathIndex++] = (LoverPosition){currentRow, currentCol};
                int tempRow = cellDetails[currentRow][currentCol].parent_i;
                int tempCol = cellDetails[currentRow][currentCol].parent_j;
                currentRow = tempRow;
                currentCol = tempCol;
            }
            loversPath[pathIndex++] = start;
            for (int i = pathIndex - 1; i >= 0; i--) {
                printf("(%d, %d) ", loversPath[i].x, loversPath[i].y);
            }
            return;
        }

        // Remove current cell from open list and mark as closed
        openList[currentIndex][0] = openList[openCount - 1][0];
        openList[currentIndex][1] = openList[openCount - 1][1];
        openCount--;
        closedList[currentRow][currentCol] = true;

        // Explore neighbors
        for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
            for (int colOffset = -1; colOffset <= 1; colOffset++) {
                if (rowOffset == 0 && colOffset == 0) continue; // Skip the current cell

                int adjRow = currentRow + rowOffset;
                int adjCol = currentCol + colOffset;

                if (isCellValid(adjRow, adjCol) && !closedList[adjRow][adjCol]) {
                    double gNew = cellDetails[currentRow][currentCol].g + (rowOffset == 0 || colOffset == 0 ? 1.0 : 1.4);
                    if (cellDetails[adjRow][adjCol].g == 0 || gNew < cellDetails[adjRow][adjCol].g) {
                        cellDetails[adjRow][adjCol].g = gNew;
                        cellDetails[adjRow][adjCol].h = calculateH(adjRow, adjCol, target);
                        cellDetails[adjRow][adjCol].f = cellDetails[adjRow][adjCol].g + cellDetails[adjRow][adjCol].h;
                        cellDetails[adjRow][adjCol].parent_i = currentRow;
                        cellDetails[adjRow][adjCol].parent_j = currentCol;

                        // Add the cell to the open list if it’s not already there
                        bool found = false;
                        for (int i = 0; i < openCount; i++) {
                            if (openList[i][0] == adjRow && openList[i][1] == adjCol) {
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            openList[openCount][0] = adjRow;
                            openList[openCount][1] = adjCol;
                            openCount++;
                        }
                    }
                }
            }
        }
    }

    printf("Sadness prevails, no path found for the lovers.\n");
}

int main() {
    LoverPosition start = {0, 0}; // Lover 1's position
    LoverPosition target = {4, 4}; // Lover 2's position

    aStarPathfinding(start, target);
    return 0;
}