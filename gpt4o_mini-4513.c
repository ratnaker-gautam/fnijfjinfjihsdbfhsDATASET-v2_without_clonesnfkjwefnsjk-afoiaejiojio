//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Definitions for the grid size and movements
#define ROW 5
#define COL 5

// Structure representing a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Cell;

// Function prototypes
void printPath(int path[], int n);
bool isSafe(int row, int col);
double calculateH(int row, int col, int dest_row, int dest_col);
void aStar(int grid[ROW][COL], int start_row, int start_col, int dest_row, int dest_col);

int main() {
    // Creating a grid to represent our path
    int grid[ROW][COL] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0 }
    };

    // Starting and destination coordinates
    int start_row = 0, start_col = 0;
    int dest_row = 4, dest_col = 4;

    // Call the A* algorithm function
    aStar(grid, start_row, start_col, dest_row, dest_col);

    return 0;
}

// Function to print the path from source to destination
void printPath(int path[], int n) {
    printf("Path from source to destination:\n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d) ", path[i] / COL, path[i] % COL);
    }
    printf("\n");
}

// Check if a cell is within the grid and is not blocked
bool isSafe(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// Calculate the heuristic (Manhattan distance) for the A* algorithm
double calculateH(int row, int col, int dest_row, int dest_col) {
    return abs(row - dest_row) + abs(col - dest_col);
}

// The A* pathfinding function
void aStar(int grid[ROW][COL], int start_row, int start_col, int dest_row, int dest_col) {
    if (!isSafe(start_row, start_col) || !isSafe(dest_row, dest_col) || grid[start_row][start_col] == 1 || grid[dest_row][dest_col] == 1) {
        printf("Start or destination is blocked or out of bounds!\n");
        return;
    }

    // Creating an open list and closed list
    bool closedList[ROW][COL] = { false };
    Cell cellDetails[ROW][COL];

    // Initializing the details for the cells
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = 0;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    // Initialize the starting cell
    int i = start_row, j = start_col;
    cellDetails[i][j].f = 0;
    cellDetails[i][j].g = 0;
    cellDetails[i][j].h = 0;

    // Open list to store nodes
    int openList[100][2]; 
    int openCount = 0; 
    openList[openCount][0] = i;
    openList[openCount][1] = j;
    openCount++;

    // Directions for movement
    int rowNum[] = {-1, 0, 0, 1};
    int colNum[] = {0, -1, 1, 0};

    // A* algorithm main loop
    while (openCount > 0) {
        // Find the node with the lowest f score
        int minIndex = 0;
        double minF = cellDetails[openList[minIndex][0]][openList[minIndex][1]].f;

        for (int k = 1; k < openCount; k++) {
            if (cellDetails[openList[k][0]][openList[k][1]].f < minF) {
                minF = cellDetails[openList[k][0]][openList[k][1]].f;
                minIndex = k;
            }
        }

        // Get the current node
        i = openList[minIndex][0];
        j = openList[minIndex][1];

        // Remove from open list and add to closed list
        openCount--;
        for (int k = minIndex; k < openCount; k++) {
            openList[k][0] = openList[k + 1][0];
            openList[k][1] = openList[k + 1][1];
        }
        closedList[i][j] = true;

        // If we reached the destination
        if (i == dest_row && j == dest_col) {
            int path[ROW * COL];
            int pathIndex = 0;

            // Backtrack to find the path
            while (cellDetails[i][j].parent_i != -1 && cellDetails[i][j].parent_j != -1) {
                path[pathIndex++] = (i * COL) + j;
                int temp_i = cellDetails[i][j].parent_i;
                int temp_j = cellDetails[i][j].parent_j;
                i = temp_i;
                j = temp_j;
            }
            path[pathIndex++] = (start_row * COL) + start_col;
            printPath(path, pathIndex);
            return;
        }

        // Explore neighboring nodes
        for (int move = 0; move < 4; move++) {
            int newRow = i + rowNum[move];
            int newCol = j + colNum[move];

            if (isSafe(newRow, newCol) && !closedList[newRow][newCol] && grid[newRow][newCol] == 0) {
                double gNew = cellDetails[i][j].g + 1;
                double hNew = calculateH(newRow, newCol, dest_row, dest_col);
                double fNew = gNew + hNew;

                if (cellDetails[newRow][newCol].f == 0 || cellDetails[newRow][newCol].f > fNew) {
                    // Update the cell details
                    cellDetails[newRow][newCol].f = fNew;
                    cellDetails[newRow][newCol].g = gNew;
                    cellDetails[newRow][newCol].h = hNew;
                    cellDetails[newRow][newCol].parent_i = i;
                    cellDetails[newRow][newCol].parent_j = j;

                    // Add to open list if not already present
                    bool found = false;
                    for (int k = 0; k < openCount; k++) {
                        if (openList[k][0] == newRow && openList[k][1] == newCol) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        openList[openCount][0] = newRow;
                        openList[openCount][1] = newCol;
                        openCount++;
                    }
                }
            }
        }
    }

    printf("Path not found!\n");
}