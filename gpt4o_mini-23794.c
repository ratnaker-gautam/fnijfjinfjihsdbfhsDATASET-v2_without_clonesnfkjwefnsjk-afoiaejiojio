//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define N 10 // Size of the grid

int grid[N][N] = {
    { 1, 1, 1, 0, 0, 0, 0, 0, 1, 1 },
    { 1, 0, 1, 0, 1, 1, 1, 0, 1, 1 },
    { 1, 0, 1, 0, 0, 0, 1, 0, 1, 1 },
    { 1, 1, 1, 1, 1, 0, 1, 0, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 1, 0, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }
};

// Structure to define a node in the grid
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// Function prototypes
bool isValid(int row, int col);
bool isDestination(int row, int col, int dest_row, int dest_col);
double calculateHValue(int row, int col, int dest_row, int dest_col);
void tracePath(Node nodeDetails[N][N], int dest_row, int dest_col);

void aStar(int start_row, int start_col, int dest_row, int dest_col) {
    // Create a closed list to track explored nodes
    bool closedList[N][N] = { false };
    
    // Create an open list to store nodes to be explored
    Node nodeDetails[N][N];

    // Set the start node's values
    nodeDetails[start_row][start_col].f = 0.0;
    nodeDetails[start_row][start_col].g = 0.0;
    nodeDetails[start_row][start_col].h = 0.0;
    nodeDetails[start_row][start_col].parent_i = start_row;
    nodeDetails[start_row][start_col].parent_j = start_col;

    // Find the node with the minimum f value
    int currentRow = start_row, currentCol = start_col;
    while (true) {
        closedList[currentRow][currentCol] = true;

        // Traverse neighbors
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) continue; // Ignore the current node
                int neighborRow = currentRow + i;
                int neighborCol = currentCol + j;

                if (isValid(neighborRow, neighborCol)) {
                    if (isDestination(neighborRow, neighborCol, dest_row, dest_col)) {
                        nodeDetails[neighborRow][neighborCol].parent_i = currentRow;
                        nodeDetails[neighborRow][neighborCol].parent_j = currentCol;
                        printf("Destination found!\n");
                        tracePath(nodeDetails, dest_row, dest_col);
                        return;
                    }

                    double gNew = nodeDetails[currentRow][currentCol].g + 1.0;
                    double hNew = calculateHValue(neighborRow, neighborCol, dest_row, dest_col);
                    double fNew = gNew + hNew;

                    if (nodeDetails[neighborRow][neighborCol].f == 0 || fNew < nodeDetails[neighborRow][neighborCol].f) {
                        nodeDetails[neighborRow][neighborCol].f = fNew;
                        nodeDetails[neighborRow][neighborCol].g = gNew;
                        nodeDetails[neighborRow][neighborCol].h = hNew;
                        nodeDetails[neighborRow][neighborCol].parent_i = currentRow;
                        nodeDetails[neighborRow][neighborCol].parent_j = currentCol;
                    }
                }
            }
        }

        // Find the next node with the lowest f score
        double min = INT_MAX;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (!closedList[i][j] && nodeDetails[i][j].f < min) {
                    min = nodeDetails[i][j].f;
                    currentRow = i;
                    currentCol = j;
                }
            }
        }

        // If no nodes left to explore
        if (min == INT_MAX) {
            printf("Destination cannot be reached.\n");
            return;
        }
    }
}

bool isValid(int row, int col) {
    return (row >= 0 && row < N && col >= 0 && col < N && grid[row][col] == 1);
}

bool isDestination(int row, int col, int dest_row, int dest_col) {
    return (row == dest_row && col == dest_col);
}

double calculateHValue(int row, int col, int dest_row, int dest_col) {
    return (double)(abs(row - dest_row) + abs(col - dest_col));
}

void tracePath(Node nodeDetails[N][N], int dest_row, int dest_col) {
    printf("Path found:\n");
    int row = dest_row;
    int col = dest_col;
    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        int temp_col = nodeDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("(%d, %d)\n", row, col);
}

int main() {
    int start_row = 0, start_col = 0, dest_row = 4, dest_col = 5;
    aStar(start_row, start_col, dest_row, dest_col);
    return 0;
}