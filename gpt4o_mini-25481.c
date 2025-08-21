//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h; // f = g + h
} Cell;

// Function prototypes
bool isSafe(int row, int col);
void printPath(Cell cellDetails[][COL], int desti, int destj);
double calculateH(int row, int col, int desti, int destj);
void findPath(int grid[ROW][COL], int srci, int srcj, int desti, int destj);

// Directions for moving in the grid (8 possible moves)
int rowNum[] = {-1, 0, 0, 1, -1, -1, 1, 1};
int colNum[] = {0, -1, 1, 0, -1, 1, -1, 1};

// Checking if the cell is safe to visit
bool isSafe(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

// Heuristic function; calculating the distance
double calculateH(int row, int col, int desti, int destj) {
    return ((double)sqrt((row - desti) * (row - desti) + (col - destj) * (col - destj)));
}

// Function to print the path from source to destination
void printPath(Cell cellDetails[][COL], int desti, int destj) {
    printf("Optimal Path from source to destination is:\n");

    int i = desti;
    int j = destj;

    // Backtrack from the destination to the source
    while (!(cellDetails[i][j].parent_i == i && cellDetails[i][j].parent_j == j)) {
        printf("-> (%d, %d) ", i, j);
        int temp_i = cellDetails[i][j].parent_i;
        int temp_j = cellDetails[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("-> (%d, %d)\n", i, j);
}

// A* Pathfinding Algorithm
void findPath(int grid[ROW][COL], int srci, int srcj, int desti, int destj) {
    // Check if the source and destination are valid
    if (grid[srci][srcj] == 0 || grid[desti][destj] == 0) {
        printf("Invalid source or destination\n");
        return;
    }

    // Create a closed list
    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    // Create a grid of cell details
    Cell cellDetails[ROW][COL];

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = INT_MAX;
            cellDetails[i][j].g = INT_MAX;
            cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    // Initialize the starting point
    cellDetails[srci][srcj].f = 0.0;
    cellDetails[srci][srcj].g = 0.0;
    cellDetails[srci][srcj].h = 0.0;

    // Create an open list to hold the nodes to be evaluated
    int openList[ROW * COL][2]; // (row, col)
    int openListSize = 0;
    openList[openListSize][0] = srci;
    openList[openListSize][1] = srcj;
    openListSize++;

    while (openListSize > 0) {
        // Sort the open list based on f value
        int minIndex = 0;
        double minF = INT_MAX;
        for (int i = 0; i < openListSize; i++) {
            if (cellDetails[openList[i][0]][openList[i][1]].f < minF) {
                minF = cellDetails[openList[i][0]][openList[i][1]].f;
                minIndex = i;
            }
        }

        int currentRow = openList[minIndex][0];
        int currentCol = openList[minIndex][1];

        // Remove the current node from the open list
        for (int i = minIndex; i < openListSize - 1; i++) {
            openList[i][0] = openList[i + 1][0];
            openList[i][1] = openList[i + 1][1];
        }
        openListSize--;

        // Mark the current node as processed
        closedList[currentRow][currentCol] = true;

        // Check if the destination is reached
        if (currentRow == desti && currentCol == destj) {
            printPath(cellDetails, desti, destj);
            return;
        }

        // Loop through the neighboring cells
        for (int move = 0; move < 8; move++) {
            int neighborRow = currentRow + rowNum[move];
            int neighborCol = currentCol + colNum[move];

            if (isSafe(neighborRow, neighborCol) && grid[neighborRow][neighborCol] == 1 && !closedList[neighborRow][neighborCol]) {
                double gNew = cellDetails[currentRow][currentCol].g + 1.0;
                double hNew = calculateH(neighborRow, neighborCol, desti, destj);
                double fNew = gNew + hNew;

                // If this is the best path so far, save it
                if (cellDetails[neighborRow][neighborCol].f == INT_MAX || cellDetails[neighborRow][neighborCol].f > fNew) {
                    // Update the neighbor
                    cellDetails[neighborRow][neighborCol].f = fNew;
                    cellDetails[neighborRow][neighborCol].g = gNew;
                    cellDetails[neighborRow][neighborCol].h = hNew;
                    cellDetails[neighborRow][neighborCol].parent_i = currentRow;
                    cellDetails[neighborRow][neighborCol].parent_j = currentCol;

                    // Add the neighbor to the open list if it's not already there
                    bool isInOpenList = false;
                    for (int i = 0; i < openListSize; i++) {
                        if (openList[i][0] == neighborRow && openList[i][1] == neighborCol) {
                            isInOpenList = true;
                            break;
                        }
                    }
                    if (!isInOpenList) {
                        openList[openListSize][0] = neighborRow;
                        openList[openListSize][1] = neighborCol;
                        openListSize++;
                    }
                }
            }
        }
    }

    printf("Path not found\n");
}

int main() {
    // Set up the grid (0 = blocked, 1 = open)
    int grid[ROW][COL] = {
        {1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
        {1, 0, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 0, 0, 0, 1, 0, 1},
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 0, 1, 0, 0, 1},
        {0, 0, 0, 0, 1, 0, 1, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    int sourceX = 0, sourceY = 0; // Source coordinates
    int destX = 8, destY = 9; // Destination coordinates
    findPath(grid, sourceX, sourceY, destX, destY);

    return 0;
}