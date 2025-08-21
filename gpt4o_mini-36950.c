//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

// Create a structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

// Function to calculate the heuristic (Manhattan distance)
double calculateH(int row, int col, int destRow, int destCol) {
    return (double)(abs(row - destRow) + abs(col - destCol));
}

// Check if a cell is valid and within the bounds of the grid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// Implementation of A* algorithm
void AStar(int startRow, int startCol, int destRow, int destCol, int grid[ROW][COL]) {
    // Surprise! Let's initialize some variables.
    Cell cellDetails[ROW][COL];
    bool closedList[ROW][COL] = {false};
    bool openList[ROW][COL] = {false};

    // Surprise! We'll use a simple queue for open cells.
    int q[ROW * COL][2], qFront = 0, qBack = 0;
    
    // Initialize the starting cell
    cellDetails[startRow][startCol].f = 0.0;
    cellDetails[startRow][startCol].g = 0.0;
    cellDetails[startRow][startCol].h = 0.0;
    cellDetails[startRow][startCol].parent_i = startRow;
    cellDetails[startRow][startCol].parent_j = startCol;

    openList[startRow][startCol] = true;
    q[qBack][0] = startRow; q[qBack++][1] = startCol;

    while (qFront < qBack) {
        int currRow = q[qFront][0];
        int currCol = q[qFront++][1];
        openList[currRow][currCol] = false;
        closedList[currRow][currCol] = true;

        // Surprise! Let's check if we've reached the destination.
        if (currRow == destRow && currCol == destCol) {
            printf("Destination Reached! Path: \n");
            while (!(currRow == startRow && currCol == startCol)) {
                printf("(%d, %d) <- ", currRow, currCol);
                int tempRow = cellDetails[currRow][currCol].parent_i;
                int tempCol = cellDetails[currRow][currCol].parent_j;
                currRow = tempRow;
                currCol = tempCol;
            }
            printf("(%d, %d)\n", startRow, startCol);
            return;
        }

        // Explore neighbors (up, down, left, right)
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if ((i == 0 && j == 0) || (abs(i) == abs(j))) continue; // Skip self and diagonal
                int neighborRow = currRow + i;
                int neighborCol = currCol + j;

                if (isValid(neighborRow, neighborCol) && grid[neighborRow][neighborCol] == 0 && !closedList[neighborRow][neighborCol]) {
                    double gNew = cellDetails[currRow][currCol].g + 1.0; // Distance from start to neighbor
                    double hNew = calculateH(neighborRow, neighborCol, destRow, destCol);
                    double fNew = gNew + hNew;

                    // If this path to the neighbor is better
                    if (!openList[neighborRow][neighborCol] || fNew < cellDetails[neighborRow][neighborCol].f) {
                        // Surprise! Updating cell details.
                        cellDetails[neighborRow][neighborCol].f = fNew;
                        cellDetails[neighborRow][neighborCol].g = gNew;
                        cellDetails[neighborRow][neighborCol].h = hNew;
                        cellDetails[neighborRow][neighborCol].parent_i = currRow;
                        cellDetails[neighborRow][neighborCol].parent_j = currCol;

                        if (!openList[neighborRow][neighborCol]) {
                            openList[neighborRow][neighborCol] = true;
                            q[qBack][0] = neighborRow; q[qBack++][1] = neighborCol;
                        }
                    }
                }
            }
        }
    }
    // If we reach here, there is no path.
    printf("No Path Found!\n");
}

int main() {
    // Surprise! A grid, where 0 means traversable and 1 means blocked!
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 1, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Surprise! Setting start and destination points.
    int startRow = 0, startCol = 0;
    int destRow = 9, destCol = 9;

    AStar(startRow, startCol, destRow, destCol, grid);

    return 0;
}