//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// These arrays are used to get row and column numbers of 4 neighbours of a given cell
int row[] = {-1, 0, 0, 1};
int col[] = {0, -1, 1, 0};

// function to check whether given cell (row, col) is valid or not
bool isSafe(int grid[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW) && (y >= 0 && y < COL) && (grid[x][y] == 1 && !visited[x][y]);
}

// DFS for finding path
bool dfs(int grid[ROW][COL], int visited[ROW][COL], int x, int y, int destX, int destY, int pathLength) {
    // if we reach the destination
    if (x == destX && y == destY) {
        printf("Path found with length %d\n", pathLength);
        return true;
    }

    // Mark this cell as visited
    visited[x][y] = true;

    // Explore all 4 directions
    for (int i = 0; i < 4; i++) {
        int newX = x + row[i];
        int newY = y + col[i];

        if (isSafe(grid, visited, newX, newY)) {
            // Recursive call
            if (dfs(grid, visited, newX, newY, destX, destY, pathLength + 1)) {
                return true;
            }
        }
    }

    // Backtrack
    visited[x][y] = false;
    return false;
}

// Main function that finds path
void findPath(int grid[ROW][COL], int startX, int startY, int destX, int destY) {
    int visited[ROW][COL];
    
    // Initialize visited array with false
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            visited[i][j] = false;
        }
    }

    // Perform DFS from the start position
    if (!dfs(grid, visited, startX, startY, destX, destY, 0)) {
        printf("No path found from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    }
}

int main() {
    // Surprise! Introducing a maze grid with 0s and 1s
    int grid[ROW][COL] = {
        {1, 0, 0, 0, 1, 0, 1, 1, 0, 1},
        {1, 1, 1, 0, 1, 0, 1, 0, 0, 1},
        {0, 0, 1, 1, 1, 0, 0, 0, 1, 1},
        {1, 0, 0, 1, 1, 1, 0, 1, 0, 0},
        {1, 1, 0, 0, 1, 1, 1, 1, 1, 1},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 1, 1, 1, 0, 1, 1, 1, 0, 1}
    };

    int startX = 0, startY = 0;  // Starting position
    int destX = 8, destY = 9;    // Destination position

    printf("Starting DFS pathfinding from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    
    // Call to find the path
    findPath(grid, startX, startY, destX, destY);

    return 0;
}