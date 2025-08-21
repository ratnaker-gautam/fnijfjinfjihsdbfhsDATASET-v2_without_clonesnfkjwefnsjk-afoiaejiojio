//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
} Cell;

typedef struct {
    int f, g, h; // f = g + h
    int x, y;
} Node;

// Function to check if a given cell is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) &&
           (col >= 0) && (col < COL);
}

// Function to check if a given cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 0;
}

// Function to check if we have reached the destination
bool isDestination(int row, int col, Node dest) {
    return row == dest.x && col == dest.y;
}

// Function to calculate heuristic value - Manhattan distance
int calculateHValue(int row, int col, Node dest) {
    return abs(row - dest.x) + abs(col - dest.y);
}

// Function to trace the path from the source to the destination
void tracePath(Cell cellDetails[ROW][COL], Node dest) {
    printf("Path: ");
    int row = dest.x, col = dest.y;

    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("-> (%d, %d)\n", row, col);
}

// A* Pathfinding Algorithm implementation
void aStarSearch(int grid[ROW][COL], Node src, Node dest) {
    if (!isValid(src.x, src.y) || !isValid(dest.x, dest.y)) {
        printf("Source or destination is invalid.\n");
        return;
    }
    if (isBlocked(grid, src.x, src.y) || isBlocked(grid, dest.x, dest.y)) {
        printf("Source or destination is blocked.\n");
        return;
    }
    
    bool closedList[ROW][COL] = {false};
    Cell cellDetails[ROW][COL]; // To store cell details

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    int openListSize = ROW * COL;
    bool openList[ROW][COL] = {false};

    openList[src.x][src.y] = true;

    Node openListNodes[openListSize];
    openListNodes[0] = src;

    int currentNodeIndex = 0;

    while (currentNodeIndex < openListSize) {
        Node currentNode = openListNodes[currentNodeIndex];

        if (isDestination(currentNode.x, currentNode.y, dest)) {
            tracePath(cellDetails, dest);
            return;
        }

        openList[currentNode.x][currentNode.y] = false;
        closedList[currentNode.x][currentNode.y] = true;

        // The next possible moves for the algorithm
        for (int rowChange = -1; rowChange <= 1; rowChange++) {
            for (int colChange = -1; colChange <= 1; colChange++) {
                if (abs(rowChange) + abs(colChange) != 1) continue; // Ignore diagonals
                
                int newRow = currentNode.x + rowChange;
                int newCol = currentNode.y + colChange;

                if (isValid(newRow, newCol) && !closedList[newRow][newCol] && !isBlocked(grid, newRow, newCol)) {
                    int gNew = currentNode.g + 1;
                    int hNew = calculateHValue(newRow, newCol, dest);
                    int fNew = gNew + hNew;

                    if (!openList[newRow][newCol]) {
                        openList[newRow][newCol] = true;
                        openListNodes[currentNodeIndex++] = (Node){fNew, gNew, hNew, newRow, newCol};
                        cellDetails[newRow][newCol].parent_i = currentNode.x;
                        cellDetails[newRow][newCol].parent_j = currentNode.y;
                    }
                }
            }
        }
    }
    
    printf("Destination not reachable.\n");
}

// Main function to drive the program
int main() {
    int grid[ROW][COL] = {
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 1, 1, 0, 0, 0, 0, 1, 0, 1},
        {0, 0, 1, 1, 0, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 1, 0, 0, 1, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

    Node src = {0, 0}; // Starting Point
    Node dest = {8, 9}; // Destination Point

    aStarSearch(grid, src, dest);

    return 0;
}