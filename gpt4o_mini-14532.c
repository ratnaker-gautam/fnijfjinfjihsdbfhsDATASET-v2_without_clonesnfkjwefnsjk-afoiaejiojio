//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// A structure to represent a node in the grid
typedef struct {
    int parent_i, parent_j; // Parent coordinates
    double f, g, h;         // Cost values
} Node;

// A function to find the least f value node
int findLowestCostNode(Node nodeDetails[ROW][COL], bool closedList[ROW][COL]) {
    double lowestCost = INT_MAX;
    int lowestIndex = -1;

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (!closedList[i][j] && nodeDetails[i][j].f < lowestCost) {
                lowestCost = nodeDetails[i][j].f;
                lowestIndex = i * COL + j; // Convert 2D coords to 1D
            }
        }
    }
    return lowestIndex;
}

// A function to check if a cell is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A function to check if a cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] != 0;
}

// A function to calculate the heuristic cost (Manhattan distance)
double calculateHeuristic(int row1, int col1, int row2, int col2) {
    return (abs(row1 - row2) + abs(col1 - col2));
}

// A function to implement the A* algorithm
void aStar(int grid[ROW][COL], int startRow, int startCol, int endRow, int endCol) {
    // Check if the start and end positions are valid
    if (!isValid(startRow, startCol) || !isValid(endRow, endCol)) {
        printf("Invalid start or end position.\n");
        return;
    }

    if (isBlocked(grid, startRow, startCol) || isBlocked(grid, endRow, endCol)) {
        printf("Start or end position is blocked.\n");
        return;
    }

    // Initialize node details and closed list
    Node nodeDetails[ROW][COL];
    bool closedList[ROW][COL] = {false};

    // Setting all node details to default
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodeDetails[i][j].f = INT_MAX;
            nodeDetails[i][j].g = INT_MAX;
            nodeDetails[i][j].h = INT_MAX;
            nodeDetails[i][j].parent_i = -1;
            nodeDetails[i][j].parent_j = -1;
        }
    }

    // Initialize starting node
    nodeDetails[startRow][startCol].f = 0;
    nodeDetails[startRow][startCol].g = 0;
    nodeDetails[startRow][startCol].h = 0;

    // Create a list to store the open nodes
    int openListSize = 0;
    int openList[ROW * COL] = {0};
    openList[openListSize++] = startRow * COL + startCol;

    // Define possible movements (up, down, left, right)
    int rowMoves[] = {-1, 1, 0, 0};
    int colMoves[] = {0, 0, -1, 1};

    while (openListSize > 0) {
        // Get the node with the lowest f value in the open list
        int lowestIndex = findLowestCostNode(nodeDetails, closedList);
        int lowestRow = lowestIndex / COL;
        int lowestCol = lowestIndex % COL;

        // If we reach the destination, print the path
        if (lowestRow == endRow && lowestCol == endCol) {
            printf("Path Found:\n");
            int pathRow = lowestRow;
            int pathCol = lowestCol;
            while (pathRow != -1 && pathCol != -1) {
                printf("(%d, %d) ", pathRow, pathCol);
                int tempRow = nodeDetails[pathRow][pathCol].parent_i;
                int tempCol = nodeDetails[pathRow][pathCol].parent_j;
                pathRow = tempRow;
                pathCol = tempCol;
            }
            printf("\n");
            return;
        }

        // Mark the node as closed
        closedList[lowestRow][lowestCol] = true;

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int newRow = lowestRow + rowMoves[i];
            int newCol = lowestCol + colMoves[i];

            if (isValid(newRow, newCol) && !closedList[newRow][newCol] && !isBlocked(grid, newRow, newCol)) {
                double newG = nodeDetails[lowestRow][lowestCol].g + 1; // Assume cost between adjacent cells is 1
                double newH = calculateHeuristic(newRow, newCol, endRow, endCol);
                double newF = newG + newH;

                // If the new node is better than existing one
                if (nodeDetails[newRow][newCol].f > newF) {
                    nodeDetails[newRow][newCol].f = newF;
                    nodeDetails[newRow][newCol].g = newG;
                    nodeDetails[newRow][newCol].h = newH;
                    nodeDetails[newRow][newCol].parent_i = lowestRow;
                    nodeDetails[newRow][newCol].parent_j = lowestCol;

                    // Add to open list if it isn't already there
                    bool inOpenList = false;
                    for (int k = 0; k < openListSize; k++) {
                        if (openList[k] == newRow * COL + newCol) {
                            inOpenList = true;
                            break;
                        }
                    }
                    if (!inOpenList) {
                        openList[openListSize++] = newRow * COL + newCol;
                    }
                }
            }
        }
    }

    printf("Path not found.\n");
}

int main() {
    // Define the grid layout
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 1, 1, 0},
        {0, 0, 1, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0}
    };

    int startRow = 0, startCol = 0; // Starting point
    int endRow = 8, endCol = 9; // Ending point

    aStar(grid, startRow, startCol, endRow, endCol);
    return 0;
}