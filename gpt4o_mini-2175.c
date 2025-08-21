//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

// Create a structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    int g, h, f; // g: cost to reach the node, h: heuristic cost, f: total cost
} Cell;

// Create a structure to represent an A* algorithm node
typedef struct {
    int x, y;
} Node;

// A utility function to check whether a cell is within bounds
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A utility function to check whether the cell is a block or not
bool isUnBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 0; // 0 represents free cell
}

// A utility function to check if the destination cell is reached
bool isDestination(int row, int col, Node dest) {
    return (row == dest.x && col == dest.y);
}

// A utility function to calculate the heuristics (Manhattan distance)
int calculateH(int row, int col, Node dest) {
    return abs(row - dest.x) + abs(col - dest.y);
}

// A utility function to trace the path from the destination to the source
void tracePath(Cell cellDetails[ROW][COL], Node dest) {
    int row = dest.x;
    int col = dest.y;
    printf("The path from source to destination is:\n");
    
    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("(%d, %d)\n", row, col);
}

// A* pathfinding algorithm implementation
void aStar(int grid[ROW][COL], Node src, Node dest) {
    if (!isValid(src.x, src.y) || !isValid(dest.x, dest.y)) {
        printf("Source or destination is invalid\n");
        return;
    }

    if (!isUnBlocked(grid, src.x, src.y) || !isUnBlocked(grid, dest.x, dest.y)) {
        printf("Source or destination is blocked\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    Cell cellDetails[ROW][COL];

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = INT_MAX; // Initialize all cells
            cellDetails[i][j].g = INT_MAX;
            cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    int i = src.x, j = src.y;
    cellDetails[i][j].f = 0;
    cellDetails[i][j].g = 0;
    cellDetails[i][j].h = 0;

    bool foundDest = false;

    // Open list declaration
    Node openList[ROW * COL];
    int openListSize = 0;

    openList[openListSize++] = src;

    while (openListSize > 0) {
        Node currentNode = openList[0];
        int currentIndex = 0;

        // Find the node with the lowest f in the open list
        for (int k = 1; k < openListSize; k++) {
            if (cellDetails[openList[k].x][openList[k].y].f < cellDetails[currentNode.x][currentNode.y].f) {
                currentNode = openList[k];
                currentIndex = k;
            }
        }

        // Remove the current node from open list
        for (int k = currentIndex; k < openListSize - 1; k++) {
            openList[k] = openList[k + 1];
        }
        openListSize--;

        int newRow, newCol;
        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                newRow = currentNode.x + x;
                newCol = currentNode.y + y;

                if (isValid(newRow, newCol)) {
                    if (isDestination(newRow, newCol, dest)) {
                        cellDetails[newRow][newCol].parent_i = currentNode.x;
                        cellDetails[newRow][newCol].parent_j = currentNode.y;
                        foundDest = true;
                        break;
                    }
                    else if (isUnBlocked(grid, newRow, newCol) && !closedList[newRow][newCol]) {
                        int gNew = cellDetails[currentNode.x][currentNode.y].g + 1;
                        int hNew = calculateH(newRow, newCol, dest);
                        int fNew = gNew + hNew;

                        if (cellDetails[newRow][newCol].f == INT_MAX || cellDetails[newRow][newCol].f > fNew) {
                            cellDetails[newRow][newCol].f = fNew;
                            cellDetails[newRow][newCol].g = gNew;
                            cellDetails[newRow][newCol].h = hNew;
                            cellDetails[newRow][newCol].parent_i = currentNode.x;
                            cellDetails[newRow][newCol].parent_j = currentNode.y;

                            // Add node to open list
                            Node nextNode = { newRow, newCol };
                            openList[openListSize++] = nextNode;
                        }
                    }
                }
            }
            if (foundDest) {
                break;
            }
        }
        closedList[currentNode.x][currentNode.y] = true;
    }

    if (foundDest) {
        tracePath(cellDetails, dest);
    } else {
        printf("No path exists from source to destination\n");
    }
}

// Driver code
int main() {
    int grid[ROW][COL] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0 }
    };

    Node source = {0, 0};
    Node destination = {4, 4};

    aStar(grid, source, destination);
    
    return 0;
}