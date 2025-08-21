//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// A structure to define a node in the pathfinding algorithm
typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

// A function to check if a given cell is valid
bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A function to check if a cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return (grid[row][col] == 1);
}

// A function to check if we have reached the destination
bool isDestination(int row, int col, Node dest) {
    return (row == dest.parent_i) && (col == dest.parent_j);
}

// A function to calculate the 'h' heuristic
double calculateH(int row, int col, Node dest) {
    return ((double)(abs(row - dest.parent_i) + abs(col - dest.parent_j)));
}

// A function to implement A* algorithm
void aStar(int grid[ROW][COL], Node start, Node dest) {
    bool closedList[ROW][COL];
    bool openList[ROW][COL];

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            openList[i][j] = false;
            closedList[i][j] = false;
        }
    }

    openList[start.parent_i][start.parent_j] = true;

    Node nodes[ROW][COL];
    nodes[start.parent_i][start.parent_j].g = 0;
    nodes[start.parent_i][start.parent_j].h = 0;
    nodes[start.parent_i][start.parent_j].f = 0;

    nodes[start.parent_i][start.parent_j].parent_i = start.parent_i;
    nodes[start.parent_i][start.parent_j].parent_j = start.parent_j;

    while (true) {
        double minF = 1e9;
        int currentRow = -1, currentCol = -1;

        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < minF) {
                    minF = nodes[i][j].f;
                    currentRow = i;
                    currentCol = j;
                }
            }
        }

        if (currentRow == -1) {
            printf("Path not found!\n");
            return;
        }

        if (isDestination(currentRow, currentCol, dest)) {
            printf("Path found!\n");
            return;
        }

        openList[currentRow][currentCol] = false;
        closedList[currentRow][currentCol] = true;

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (abs(i) + abs(j) == 1) { // Move only in 4 possible directions
                    int adjacentRow = currentRow + i;
                    int adjacentCol = currentCol + j;

                    if (isValid(adjacentRow, adjacentCol) && !isBlocked(grid, adjacentRow, adjacentCol) && !closedList[adjacentRow][adjacentCol]) {
                        double gNew = nodes[currentRow][currentCol].g + 1; // assume cost between two nodes is 1
                        double hNew = calculateH(adjacentRow, adjacentCol, dest);
                        double fNew = gNew + hNew;

                        if (!openList[adjacentRow][adjacentCol] || fNew < nodes[adjacentRow][adjacentCol].f) {
                            nodes[adjacentRow][adjacentCol].g = gNew;
                            nodes[adjacentRow][adjacentCol].h = hNew;
                            nodes[adjacentRow][adjacentCol].f = fNew;
                            nodes[adjacentRow][adjacentCol].parent_i = currentRow;
                            nodes[adjacentRow][adjacentCol].parent_j = currentCol;
                            openList[adjacentRow][adjacentCol] = true;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1, 1, 0, 0, 0, 0}
    };

    Node start = {0, 0};
    Node dest = {8, 9};

    aStar(grid, start, dest);

    return 0;
}