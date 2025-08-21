//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

// Structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// Function prototypes
double calculateHValue(int row, int col, int dest_row, int dest_col);
void printPath(Node cellDetails[][COL], int dest_i, int dest_j);
bool isValid(int row, int col);
bool isUnBlocked(int grid[ROW][COL], int row, int col);
bool isDestination(int row, int col, int dest_row, int dest_col);
void aStarSearch(int grid[ROW][COL], int src_row, int src_col, int dest_row, int dest_col);

// Main function astonishes the user
int main() {
    // Surprise! Here's a grid with obstacles
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 0, 1, 1, 0},
        {1, 1, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 0, 1},
        {0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0}
    };

    int src_row = 0, src_col = 0; // Starting position
    int dest_row = 9, dest_col = 9; // Destination position

    printf("Surprise! Let's find the best path from (%d, %d) to (%d, %d).\n", src_row, src_col, dest_row, dest_col);
    aStarSearch(grid, src_row, src_col, dest_row, dest_col);

    return 0;
}

double calculateHValue(int row, int col, int dest_row, int dest_col) {
    return ((double)sqrt((row - dest_row) * (row - dest_row) +
                        (col - dest_col) * (col - dest_col)));
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

bool isUnBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 0;
}

bool isDestination(int row, int col, int dest_row, int dest_col) {
    return (row == dest_row) && (col == dest_col);
}

void printPath(Node cellDetails[][COL], int dest_i, int dest_j) {
    printf("Surprising Path: ");
    int i = dest_i, j = dest_j;
    
    while (!(cellDetails[i][j].parent_i == i && cellDetails[i][j].parent_j == j)) {
        printf("(%d, %d) <- ", i, j);
        int temp_i = cellDetails[i][j].parent_i;
        j = cellDetails[i][j].parent_j;
        i = temp_i;
    }
    printf("(%d, %d)\n", i, j);
}

void aStarSearch(int grid[ROW][COL], int src_row, int src_col, int dest_row, int dest_col) {
    if (!isValid(src_row, src_col) || !isValid(dest_row, dest_col)) {
        printf("Source or destination is invalid!\n");
        return;
    }

    if (!isUnBlocked(grid, src_row, src_col) || !isUnBlocked(grid, dest_row, dest_col)) {
        printf("Source or destination is blocked!\n");
        return;
    }

    if (isDestination(src_row, src_col, dest_row, dest_col)) {
        printf("We are already at the destination!\n");
        return;
    }

    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    Node cellDetails[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = INT_MAX; // Initialize f as infinite
            cellDetails[i][j].g = INT_MAX; // Initialize g as infinite
            cellDetails[i][j].h = INT_MAX; // Initialize h as infinite
            cellDetails[i][j].parent_i = -1; // Parent of cell
            cellDetails[i][j].parent_j = -1; // Parent of cell
        }
    }

    // Set the starting cell values
    cellDetails[src_row][src_col].f = 0.0;
    cellDetails[src_row][src_col].g = 0.0;
    cellDetails[src_row][src_col].h = 0.0;
    cellDetails[src_row][src_col].parent_i = src_row;
    cellDetails[src_row][src_col].parent_j = src_col;

    // Create a list of open cells
    int openList[ROW * COL][2]; // [row, col]
    int openListSize = 0;
    openList[openListSize][0] = src_row;
    openList[openListSize][1] = src_col;
    openListSize++;

    // Surprise logic of A* algorithm lies ahead.
    while (openListSize > 0) {
        int currentIndex = 0;
        double minFValue = INT_MAX;
        
        for (int i = 0; i < openListSize; i++) {
            int row = openList[i][0];
            int col = openList[i][1];
            if (cellDetails[row][col].f < minFValue) {
                minFValue = cellDetails[row][col].f;
                currentIndex = i;
            }
        }

        // Move from openList to closedList
        int i = openList[currentIndex][0];
        int j = openList[currentIndex][1];
        openList[currentIndex][0] = openList[openListSize - 1][0];
        openList[currentIndex][1] = openList[openListSize - 1][1];
        openListSize--;
        closedList[i][j] = true;

        // Check all neighbors
        for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
            for (int colOffset = -1; colOffset <= 1; colOffset++) {
                if (abs(rowOffset) + abs(colOffset) == 1) { // Check adjacent cells
                    int newRow = i + rowOffset;
                    int newCol = j + colOffset;

                    // If cell is valid
                    if (isValid(newRow, newCol)) {
                        if (isDestination(newRow, newCol, dest_row, dest_col)) {
                            // Destination found!
                            cellDetails[newRow][newCol].parent_i = i;
                            cellDetails[newRow][newCol].parent_j = j;
                            printf("Destination found!\n");
                            printPath(cellDetails, dest_row, dest_col);
                            return;
                        } else if (!closedList[newRow][newCol] && isUnBlocked(grid, newRow, newCol)) {
                            double gNew = cellDetails[i][j].g + 1.0;
                            double hNew = calculateHValue(newRow, newCol, dest_row, dest_col);
                            double fNew = gNew + hNew;

                            if (cellDetails[newRow][newCol].f == INT_MAX || cellDetails[newRow][newCol].f > fNew) {
                                openList[openListSize][0] = newRow;
                                openList[openListSize][1] = newCol;
                                openListSize++;

                                cellDetails[newRow][newCol].f = fNew;
                                cellDetails[newRow][newCol].g = gNew;
                                cellDetails[newRow][newCol].h = hNew;
                                cellDetails[newRow][newCol].parent_i = i;
                                cellDetails[newRow][newCol].parent_j = j;
                            }
                        }
                    }
                }
            }
        }
    }

    // If there is no path to the destination
    printf("No path exists!\n");
}