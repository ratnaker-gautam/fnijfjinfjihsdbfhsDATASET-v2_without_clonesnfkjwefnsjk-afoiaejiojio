//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

// Node structure for A* algorithm
typedef struct Node {
    int parent_i, parent_j; // Parent node coordinates
    double f, g, h; // Cost values
} Node;

// Function to check if a cell is valid
bool isValid(int row, int col) {
    return (row >= 0 && row < ROW) && (col >= 0 && col < COL);
}

// Function to check if a cell is an obstacle
bool isObstacle(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 1;
}

// Function to check if we have reached the destination
bool isDestination(int row, int col, int destRow, int destCol) {
    return row == destRow && col == destCol;
}

// Function to print the path
void printPath(Node nodeDetails[ROW][COL], int destRow, int destCol) {
    printf("Path to destination:\n");
    int row = destRow;
    int col = destCol;
    
    while (nodeDetails[row][col].parent_i != -1 && nodeDetails[row][col].parent_j != -1) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        col = nodeDetails[row][col].parent_j;
        row = temp_row;
    }
    printf("(start)\n");
}

// A* pathfinding algorithm
void aStar(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol) {
    // Create a 2D array to store details of each node
    Node nodeDetails[ROW][COL];
    
    // Initialize nodes
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodeDetails[i][j].f = INT_MAX;
            nodeDetails[i][j].g = INT_MAX;
            nodeDetails[i][j].h = INT_MAX;
            nodeDetails[i][j].parent_i = -1;
            nodeDetails[i][j].parent_j = -1;
        }
    }

    int openList[ROW * COL][2]; // List of open nodes
    int openListSize = 0;

    // Start node details
    nodeDetails[startRow][startCol].g = 0.0;
    nodeDetails[startRow][startCol].h = 0.0;
    nodeDetails[startRow][startCol].f = nodeDetails[startRow][startCol].g + nodeDetails[startRow][startCol].h;

    openList[openListSize][0] = startRow;
    openList[openListSize][1] = startCol;
    openListSize++;

    while (openListSize > 0) {
        // Find the node with the least f value
        int minIndex = -1;
        double minF = INT_MAX;

        for (int i = 0; i < openListSize; i++) {
            int row = openList[i][0];
            int col = openList[i][1];
            if (nodeDetails[row][col].f < minF) {
                minF = nodeDetails[row][col].f;
                minIndex = i;
            }
        }

        int currentRow = openList[minIndex][0];
        int currentCol = openList[minIndex][1];

        // If we reached the destination, print the path
        if (isDestination(currentRow, currentCol, destRow, destCol)) {
            printPath(nodeDetails, destRow, destCol);
            return;
        }

        // Remove the current node from open list
        openList[minIndex][0] = openList[openListSize - 1][0];
        openList[minIndex][1] = openList[openListSize - 1][1];
        openListSize--;

        // Explore 8 possible movements (horizontal, vertical, diagonal)
        for (int newRow = currentRow - 1; newRow <= currentRow + 1; newRow++) {
            for (int newCol = currentCol - 1; newCol <= currentCol + 1; newCol++) {
                if (isValid(newRow, newCol) && !isObstacle(grid, newRow, newCol)) {
                    double gNew = nodeDetails[currentRow][currentCol].g + 1; // Cost from start to neighbor

                    // If the new path to neighbor is shorter
                    if (gNew < nodeDetails[newRow][newCol].g) {
                        nodeDetails[newRow][newCol].g = gNew;
                        nodeDetails[newRow][newCol].h = (double)(abs(newRow - destRow) + abs(newCol - destCol));
                        nodeDetails[newRow][newCol].f = nodeDetails[newRow][newCol].g + nodeDetails[newRow][newCol].h;
                        nodeDetails[newRow][newCol].parent_i = currentRow;
                        nodeDetails[newRow][newCol].parent_j = currentCol;
                        
                        // Check if the node is already in the open list
                        bool foundInOpenList = false;
                        for (int i = 0; i < openListSize; i++) {
                            if (openList[i][0] == newRow && openList[i][1] == newCol) {
                                foundInOpenList = true;
                                break;
                            }
                        }

                        // If it’s not in the open list, add it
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

    // If we reach here, then there is no path
    printf("Destination not reachable!\n");
}

int main() {
    // Sample grid with obstacles (1 = obstacle, 0 = free)
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {0, 1, 1, 0, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 1, 0, 1},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    int startRow = 0, startCol = 0; // Starting position
    int destRow = 9, destCol = 9; // Destination position

    aStar(grid, startRow, startCol, destRow, destCol);

    return 0;
}