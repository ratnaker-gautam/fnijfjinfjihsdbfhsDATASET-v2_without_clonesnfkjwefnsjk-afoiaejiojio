//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

// A structure to represent a node in the grid 
typedef struct {
    int parent_i, parent_j; 
    double f, g, h; 
} Node;

// A utility function to check if a given cell (row, col) is a valid cell or not 
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A utility function to check if the cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return (grid[row][col] == 1);
}

// A utility function to check if destination cell has been reached
bool isDestination(int row, int col, int destRow, int destCol) {
    return (row == destRow && col == destCol);
}

// A heuristic function to calculate the Manhattan distance
double calculateH(int row, int col, int destRow, int destCol) {
    return (double)(abs(row - destRow) + abs(col - destCol));
}

// A function to trace the path from the source to the destination 
void tracePath(Node nodeDetails[ROW][COL], int destRow, int destCol) {
    int row = destRow;
    int col = destCol;
    printf("Path from source to destination:\n");
    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        int temp_col = nodeDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("-> (%d, %d)\n", row, col);
}

// A function that finds the shortest path in a grid using A* algorithm
void aStarSearch(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol) {
    if (!isValid(startRow, startCol) || !isValid(destRow, destCol)) {
        printf("Invalid start or destination!\n");
        return;
    }
    if (isBlocked(grid, startRow, startCol) || isBlocked(grid, destRow, destCol)) {
        printf("Start or destination blocked!\n");
        return;
    }
    bool closedList[ROW][COL] = { false };
    bool openList[ROW][COL] = { false };

    Node nodeDetails[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            nodeDetails[i][j] = (Node){ -1, -1, INT_MAX, INT_MAX, INT_MAX };

    int i = startRow, j = startCol;
    nodeDetails[i][j].g = 0.0;
    nodeDetails[i][j].h = 0.0;
    nodeDetails[i][j].f = 0.0;
    nodeDetails[i][j].parent_i = i;
    nodeDetails[i][j].parent_j = j;

    openList[i][j] = true;
    int openListCount = 1;
    while (openListCount > 0) {
        double minF = INT_MAX;
        int minIndexI = -1, minIndexJ = -1;
        
        for (int r = 0; r < ROW; r++)
            for (int c = 0; c < COL; c++)
                if (openList[r][c] && (nodeDetails[r][c].f < minF)) {
                    minF = nodeDetails[r][c].f;
                    minIndexI = r;
                    minIndexJ = c;
                }

        if (isDestination(minIndexI, minIndexJ, destRow, destCol)) {
            tracePath(nodeDetails, destRow, destCol);
            return;
        }

        openList[minIndexI][minIndexJ] = false;
        closedList[minIndexI][minIndexJ] = true;
        openListCount--;

        for (int newRow = -1; newRow <= 1; newRow++)
            for (int newCol = -1; newCol <= 1; newCol++)
                if (abs(newRow) != abs(newCol)) { // Skip diagonals
                    int adjRow = minIndexI + newRow;
                    int adjCol = minIndexJ + newCol;

                    if (isValid(adjRow, adjCol) && !isBlocked(grid, adjRow, adjCol) && !closedList[adjRow][adjCol]) {
                        double gNew = nodeDetails[minIndexI][minIndexJ].g + 1.0;
                        double hNew = calculateH(adjRow, adjCol, destRow, destCol);
                        double fNew = gNew + hNew;

                        if (nodeDetails[adjRow][adjCol].f == INT_MAX || nodeDetails[adjRow][adjCol].f > fNew) {
                            nodeDetails[adjRow][adjCol] = (Node){ minIndexI, minIndexJ, fNew, gNew, hNew };
                            openList[adjRow][adjCol] = true;
                            openListCount++;
                        }
                    }
                }
    }

    printf("No path found!\n");
}

// Main function
int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {0, 1, 1, 0, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 0, 1},
        {0, 1, 1, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    };

    int startRow = 0, startCol = 0; // Start position
    int destRow = 9, destCol = 9;    // Destination position

    aStarSearch(grid, startRow, startCol, destRow, destCol);
    
    return 0;
}