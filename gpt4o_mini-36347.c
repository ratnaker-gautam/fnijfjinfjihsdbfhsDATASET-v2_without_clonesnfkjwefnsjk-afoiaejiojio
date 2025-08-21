//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A structure to represent a node in the path
typedef struct Node {
    int parent_i, parent_j; // Parent coordinates
    double f, g, h; // Cost parameters
} Node;

// Creating a function to check if a given cell is valid
bool isValid(int row, int col, bool grid[ROW][COL]) {
    // Check if within bounds and not blocked
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && grid[row][col];
}

// Function to check if the destination has been reached
bool isDestination(int row, int col, int dest[2]) {
    return (row == dest[0] && col == dest[1]);
}

// Function to calculate 'h' heuristics using Euclidean distance
double calculateH(int row, int col, int dest[2]) {
    return ((row - dest[0]) * (row - dest[0])) + ((col - dest[1]) * (col - dest[1]));
}

// Function to trace the path from the destination to the source
void tracePath(Node nodeDetails[ROW][COL], int dest[2]) {
    printf("Path found: ");
    int row = dest[0];
    int col = dest[1];
    
    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf(" -> (%d, %d)", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        int temp_col = nodeDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf(" -> (%d, %d)", row, col);
    printf("\n");
}

// A function to implement the A* Pathfinding algorithm
void aStarPathfinding(bool grid[ROW][COL], int start[2], int dest[2]) {
    // Node details: parent coordinates and cost values
    Node nodeDetails[ROW][COL];

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    bool openList[ROW][COL];
    memset(openList, false, sizeof(openList));

    int i, j;

    i = start[0];
    j = start[1];

    nodeDetails[i][j].f = 0.0;
    nodeDetails[i][j].g = 0.0;
    nodeDetails[i][j].h = 0.0;
    nodeDetails[i][j].parent_i = i;
    nodeDetails[i][j].parent_j = j;

    openList[i][j] = true;

    while (true) {
        // Check if destination is reached
        if (isDestination(i, j, dest)) {
            tracePath(nodeDetails, dest);
            return;
        }

        // Lowest f value on open list as current position
        double minF = 1e9; 
        for (int x = 0; x < ROW; x++) {
            for (int y = 0; y < COL; y++) {
                if (openList[x][y] && nodeDetails[x][y].f < minF) {
                    minF = nodeDetails[x][y].f;
                    i = x;
                    j = y;
                }
            }
        }

        // Remove current node from openList and add to closedList
        openList[i][j] = false;
        closedList[i][j] = true;

        // Explore neighbors
        for (int newRow = -1; newRow <= 1; newRow++) {
            for (int newCol = -1; newCol <= 1; newCol++) {
                if (abs(newRow) == abs(newCol)) // Skip diagonals
                    continue;

                int adjacentRow = i + newRow;
                int adjacentCol = j + newCol;

                if (isValid(adjacentRow, adjacentCol, grid) && !closedList[adjacentRow][adjacentCol]) {
                    double gNew = nodeDetails[i][j].g + 1.0;
                    double hNew = calculateH(adjacentRow, adjacentCol, dest);
                    double fNew = gNew + hNew;

                    if (!openList[adjacentRow][adjacentCol] || (nodeDetails[adjacentRow][adjacentCol].f > fNew)) {
                        nodeDetails[adjacentRow][adjacentCol].f = fNew;
                        nodeDetails[adjacentRow][adjacentCol].g = gNew;
                        nodeDetails[adjacentRow][adjacentCol].h = hNew;
                        nodeDetails[adjacentRow][adjacentCol].parent_i = i;
                        nodeDetails[adjacentRow][adjacentCol].parent_j = j;

                        openList[adjacentRow][adjacentCol] = true;
                    }
                }
            }
        }
    }
}

// Function to display the grid
void displayGrid(bool grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%c ", grid[i][j] ? '.' : '#');
        }
        printf("\n");
    }
}

int main() {
    // Create a grid of 0s and 1s (0 is free, 1 is blocked)
    bool grid[ROW][COL] = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 0, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    };

    int start[2] = {1, 1}; // Starting position
    int dest[2] = {7, 8};  // Destination position

    printf("Grid representation:\n");
    displayGrid(grid);

    aStarPathfinding(grid, start, dest);
    
    return 0;
}