//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Define possible movements (right, down, left, up)
int rowMove[] = {0, 1, 0, -1};
int colMove[] = {1, 0, -1, 0};

// A utility function to check if the cell (x, y) is valid (within bounds and not blocked)
bool isSafe(int grid[ROW][COL], int x, int y, bool visited[ROW][COL]) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && grid[x][y] == 1 && !visited[x][y]);
}

// DFS based pathfinding algorithm
bool DFS(int grid[ROW][COL], int x, int y, int destX, int destY, bool visited[ROW][COL]) {
    if (x == destX && y == destY) {
        return true; // Destination reached
    }

    // Mark the cell as visited
    visited[x][y] = true;

    // Explore in all four possible directions
    for (int i = 0; i < 4; i++) {
        int newX = x + rowMove[i];
        int newY = y + colMove[i];

        // If the new cell is safe and not visited
        if (isSafe(grid, newX, newY, visited)) {
            if (DFS(grid, newX, newY, destX, destY, visited)) {
                return true; // Path found
            }
        }
    }

    // Backtrack and unmark the cell
    visited[x][y] = false;
    return false; // No path found
}

// Function to initiate the pathfinding
bool findPath(int grid[ROW][COL], int startX, int startY, int destX, int destY) {
    bool visited[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            visited[i][j] = false; // Initialize all cells as not visited
        }
    }

    return DFS(grid, startX, startY, destX, destY, visited);
}

// Function to print the grid
void printGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Define a grid with 1 as passable and 0 as blocked
    int grid[ROW][COL] = {
        {1, 0, 1, 1, 0, 1, 0, 1, 1, 1},
        {1, 1, 1, 0, 1, 0, 1, 0, 0, 1},
        {0, 1, 0, 1, 1, 0, 1, 1, 0, 1},
        {1, 0, 1, 0, 1, 1, 0, 0, 1, 1},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 1},
        {1, 1, 1, 0, 1, 0, 1, 1, 0, 1},
        {1, 0, 1, 1, 1, 0, 0, 1, 1, 1},
        {1, 1, 0, 0, 0, 1, 1, 1, 0, 1}
    };

    printf("Grid (1 = passable, 0 = blocked):\n");
    printGrid(grid);

    int startX = 0, startY = 0;  // Starting point
    int destX = 8, destY = 9;    // Destination point

    if (findPath(grid, startX, startY, destX, destY)) {
        printf("Path found from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    }

    return 0;
}