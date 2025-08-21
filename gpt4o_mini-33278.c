//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

// A structure to represent a cell in the grid
typedef struct {
    int parent_i, parent_j; // Coordinates of the parent cell
    int f, g, h; // f = g + h, where g is the cost from the start node to the current cell and h is the heuristic cost
} Cell;

// Function prototypes
void printPath(int parent[ROW][COL], int j);
bool isSafe(int row, int col, int grid[ROW][COL]);
int heuristic(int row, int col, int dest[2]);
void aStar(int grid[ROW][COL], int start[2], int dest[2]);

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0}
    };

    int start[2] = {0, 0};
    int dest[2] = {4, 4};
  
    aStar(grid, start, dest);
  
    return 0;
}

// Function to print the path from the start to the destination
void printPath(int parent[ROW][COL], int j) {
    // Backtrack the path from destination to start using parent array
    if (parent[0][j] == -1) {
        printf("Path not found\n");
        return;
    }

    printf("Path: ");
    int idx = j;
    for (int i = 0; i < ROW; i++) {
        if (parent[i][idx] != -1) {
            printf("(%d, %d) ", i, idx);
            idx = parent[i][idx];
        }
    }
    printf("\n");
}

// Function to check if a cell is safe to visit
bool isSafe(int row, int col, int grid[ROW][COL]) {
    if (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0) {
        return true;
    }
    return false;
}

// Function to calculate the heuristic (Manhattan distance in this case)
int heuristic(int row, int col, int dest[2]) {
    return abs(row - dest[0]) + abs(col - dest[1]);
}

// Function that implements A* algorithm
void aStar(int grid[ROW][COL], int start[2], int dest[2]) {
    // Create a 2D array to hold the visited status of cells
    bool closedList[ROW][COL] = {false};
    // Create a 2D array to hold the parent information
    int parent[ROW][COL];
    
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            parent[i][j] = -1;

    // Create a priority queue for the open list
    Cell openList[ROW * COL];
    int openListCount = 0;

    // Add the starting cell to the open list
    openList[openListCount].parent_i = start[0];
    openList[openListCount].parent_j = start[1];
    openList[openListCount].g = 0;
    openList[openListCount].h = heuristic(start[0], start[1], dest);
    openList[openListCount].f = openList[openListCount].g + openList[openListCount].h;
    openListCount++;

    while (openListCount > 0) {
        // Find the cell with the lowest f value in the open list
        int minIndex = 0;
        for (int i = 1; i < openListCount; i++) {
            if (openList[i].f < openList[minIndex].f) {
                minIndex = i;
            }
        }
        
        Cell current = openList[minIndex];

        // Check if we have reached the destination
        if (current.parent_i == dest[0] && current.parent_j == dest[1]) {
            printPath(parent, current.parent_j);
            return;
        }

        // Remove the current cell from the open list and add it to the closed list
        for (int i = minIndex; i < openListCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openListCount--;
        closedList[current.parent_i][current.parent_j] = true;

        // Check the adjacent cells (up, down, left, right)
        int rowMove[] = {-1, 1, 0, 0};
        int colMove[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int newRow = current.parent_i + rowMove[i];
            int newCol = current.parent_j + colMove[i];

            if (isSafe(newRow, newCol, grid) && !closedList[newRow][newCol]) {
                int gNew = current.g + 1;
                int hNew = heuristic(newRow, newCol, dest);
                int fNew = gNew + hNew;
                
                // Check if this cell is already in the open list
                bool inOpenList = false;
                for (int j = 0; j < openListCount; j++) {
                    if (openList[j].parent_i == newRow && openList[j].parent_j == newCol) {
                        inOpenList = true;
                        break;
                    }
                }

                if (!inOpenList) {
                    parent[newRow][newCol] = current.parent_j; // Update parent
                    openList[openListCount].parent_i = newRow;
                    openList[openListCount].parent_j = newCol;
                    openList[openListCount].g = gNew;
                    openList[openListCount].h = hNew;
                    openList[openListCount].f = fNew;
                    openListCount++;
                }
            }
        }
    }

    printf("No path found\n");
}