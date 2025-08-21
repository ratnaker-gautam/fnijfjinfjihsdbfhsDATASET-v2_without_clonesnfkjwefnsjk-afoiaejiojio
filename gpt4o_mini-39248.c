//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to represent a node in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// A utility function to check if a given cell (row, col) is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A utility function to check if the given cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] != 0;
}

// A utility function to check if we reached the destination cell
bool isDestination(int row, int col, int dest[2]) {
    return row == dest[0] && col == dest[1];
}

// A utility function to calculate the 'h' value (Heuristic)
double calculateHValue(int row, int col, int dest[2]) {
    return (double)(abs(row - dest[0]) + abs(col - dest[1]));
}

// A utility function to print the path from the source to the destination
void printPath(Node nodeDetails[ROW][COL], int dest[2]) {
    printf("Path from source to destination:\n");
    int row = dest[0];
    int col = dest[1];
    
    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf(" -> (%d, %d)", row, col);
        int tmp_row = nodeDetails[row][col].parent_i;
        int tmp_col = nodeDetails[row][col].parent_j;
        row = tmp_row;
        col = tmp_col;
    }

    printf(" -> (%d, %d)\n", row, col); // Print starting point
}

// A utility function to perform the A* algorithm
void aStar(int grid[ROW][COL], int start[2], int dest[2]) {
    if (!isValid(start[0], start[1]) || !isValid(dest[0], dest[1])) {
        printf("Source or destination is invalid.\n");
        return;
    }

    if (isBlocked(grid, start[0], start[1]) || isBlocked(grid, dest[0], dest[1])) {
        printf("Source or destination is blocked.\n");
        return;
    }

    // Initialize the node details
    Node nodeDetails[ROW][COL];

    // Initialize the open and close lists
    bool closedList[ROW][COL] = {false};
    bool openList[ROW][COL] = {false};
    
    // Initialize all nodes
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodeDetails[i][j].f = INT_MAX;
            nodeDetails[i][j].g = INT_MAX;
            nodeDetails[i][j].h = INT_MAX;
            nodeDetails[i][j].parent_i = -1;
            nodeDetails[i][j].parent_j = -1;
        }
    }

    // Initialize the starting node
    int i = start[0];
    int j = start[1];
    nodeDetails[i][j].g = 0;
    nodeDetails[i][j].h = 0;
    nodeDetails[i][j].f = nodeDetails[i][j].g + nodeDetails[i][j].h;
    openList[i][j] = true;

    // The main loop for the A* algorithm
    while (true) {
        double minF = INT_MAX;
        int minIndexI = -1;
        int minIndexJ = -1;

        // Find the node with the lowest 'f' value
        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (openList[i][j] && nodeDetails[i][j].f < minF) {
                    minF = nodeDetails[i][j].f;
                    minIndexI = i;
                    minIndexJ = j;
                }
            }
        }

        // If we didn't find a node, break
        if (minIndexI == -1) {
            printf("Path not found.\n");
            return;
        }

        // Get the current node
        int currentRow = minIndexI;
        int currentCol = minIndexJ;

        // If we reached the destination
        if (isDestination(currentRow, currentCol, dest)) {
            printPath(nodeDetails, dest);
            return;
        }

        // Mark current node as closed
        openList[currentRow][currentCol] = false;
        closedList[currentRow][currentCol] = true;

        // Explore the possible movements (8 directions)
        for (int newRow = -1; newRow <= 1; newRow++) {
            for (int newCol = -1; newCol <= 1; newCol++) {
                if (newRow == 0 && newCol == 0) continue;

                int adjacentRow = currentRow + newRow;
                int adjacentCol = currentCol + newCol;

                // Check if the adjacent node is valid
                if (isValid(adjacentRow, adjacentCol) && !isBlocked(grid, adjacentRow, adjacentCol) && !closedList[adjacentRow][adjacentCol]) {
                    double gNew = nodeDetails[currentRow][currentCol].g + ((newRow == 0 || newCol == 0) ? 1.0 : 1.414); // Diagonal cost
                    
                    // If it's not on the open list or we found a better path
                    if (!openList[adjacentRow][adjacentCol] || gNew < nodeDetails[adjacentRow][adjacentCol].g) {
                        nodeDetails[adjacentRow][adjacentCol].g = gNew;
                        nodeDetails[adjacentRow][adjacentCol].h = calculateHValue(adjacentRow, adjacentCol, dest);
                        nodeDetails[adjacentRow][adjacentCol].f = nodeDetails[adjacentRow][adjacentCol].g + nodeDetails[adjacentRow][adjacentCol].h;
                        nodeDetails[adjacentRow][adjacentCol].parent_i = currentRow;
                        nodeDetails[adjacentRow][adjacentCol].parent_j = currentCol;
                        openList[adjacentRow][adjacentCol] = true;
                    }
                }
            }
        }
    }
}

// Main function to test the A* algorithm
int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    int start[2] = {0, 0}; // Starting point
    int dest[2] = {8, 9};  // Destination point
    aStar(grid, start, dest);
    
    return 0;
}