//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

// A structure to define a cell in the grid
typedef struct {
    int parent_i, parent_j; // Parent Node
    int f, g, h; // f = g + h
} Cell;

// A structure to represent a point in the grid
typedef struct {
    int x, y;
} Point;

// Function to check if a point is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && 
           (col >= 0) && (col < COL);
}

// Function to check if the cell is blocked
bool isUnBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 1; // 1 means it is free
}

// Function to check if we reached the destination
bool isDestination(int row, int col, Point dest) {
    return (row == dest.x) && (col == dest.y);
}

// Function to calculate h, the heuristic for A*
int calculateH(Point src, Point dest) {
    return abs(src.x - dest.x) + abs(src.y - dest.y); // Manhattan distance
}

// Function to print the path from the source to destination
void printPath(Cell cellDetails[ROW][COL], Point dest) {
    printf("The path is: ");
    int row = dest.x;
    int col = dest.y;
    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col)) {
        printf("-> (%d, %d) ", row, col);
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("-> (%d, %d)\n", row, col);
}

// A* algorithm to find the shortest path
void AStar(int grid[ROW][COL], Point src, Point dest) {
    if (!isValid(src.x, src.y) || !isValid(dest.x, dest.y)) {
        printf("Source or destination is invalid.\n");
        return;
    }

    if (!isUnBlocked(grid, src.x, src.y) || !isUnBlocked(grid, dest.x, dest.y)) {
        printf("Source or destination is blocked.\n");
        return;
    }

    if (isDestination(src.x, src.y, dest)) {
        printf("We are already at the destination!\n");
        return;
    }

    // Create a closed list
    bool closedList[ROW][COL] = {false};
    
    // Create a 2D array to keep track of cell details
    Cell cellDetails[ROW][COL];

    // Initialize all cell details
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = INT_MAX;
            cellDetails[i][j].g = INT_MAX;
            cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    // Initializing the starting position
    int i = src.x, j = src.y;
    cellDetails[i][j].f = 0;
    cellDetails[i][j].g = 0;
    cellDetails[i][j].h = 0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    // Create open list
    bool openList[ROW][COL] = {false};
    openList[i][j] = true;

    // Start looping
    while (true) {
        int minF = INT_MAX;
        Point current;

        for (int row = 0; row < ROW; row++) {
            for (int col = 0; col < COL; col++) {
                if (openList[row][col] && cellDetails[row][col].f < minF) {
                    minF = cellDetails[row][col].f;
                    current.x = row;
                    current.y = col;
                }
            }
        }

        // If there's no valid point found
        if (minF == INT_MAX) {
            printf("Path does not exist.\n");
            return;
        }

        // If destination is reached
        if (isDestination(current.x, current.y, dest)) {
            printPath(cellDetails, dest);
            return;
        }

        // Mark current node as closed
        openList[current.x][current.y] = false;
        closedList[current.x][current.y] = true;

        // Looping in all 8 directions
        for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
            for (int colOffset = -1; colOffset <= 1; colOffset++) {
                if (rowOffset == 0 && colOffset == 0) continue; // Skip the current position

                int newRow = current.x + rowOffset;
                int newCol = current.y + colOffset;

                if (isValid(newRow, newCol) && isUnBlocked(grid, newRow, newCol) && !closedList[newRow][newCol]) {
                    int gNew = cellDetails[current.x][current.y].g + ((abs(rowOffset) + abs(colOffset)) == 2 ? 14 : 10);
                    int hNew = calculateH((Point){newRow, newCol}, dest);
                    int fNew = gNew + hNew;

                    // If this path to the neighbor is better than previous one
                    if (fNew < cellDetails[newRow][newCol].f) {
                        cellDetails[newRow][newCol].f = fNew;
                        cellDetails[newRow][newCol].g = gNew;
                        cellDetails[newRow][newCol].h = hNew;
                        cellDetails[newRow][newCol].parent_i = current.x;
                        cellDetails[newRow][newCol].parent_j = current.y;

                        openList[newRow][newCol] = true; // Add to open list if not already
                    }
                }
            }
        }
    }
}

int main() {
    // Let's define a grid
    int grid[ROW][COL] = { 
        { 1, 1, 1, 1, 1, 0, 1, 1, 1, 1 },
        { 0, 0, 0, 1, 0, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 0, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 0, 1, 1, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 1, 1 }
    };

    Point src = {0, 0}; // Starting point
    Point dest = {7, 9}; // Destination point

    printf("A* Pathfinding from (%d, %d) to (%d, %d)\n", src.x, src.y, dest.x, dest.y);
    AStar(grid, src, dest);

    return 0;
}