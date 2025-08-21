//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Claude Shannon
#include <stdio.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// Directions arrays to avoid hardcoding values
int rowDir[] = { -1, 1, 0, 0 };
int colDir[] = { 0, 0, -1, 1 };

// Function to check if a position is valid and not a wall
bool isSafe(int maze[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1 && !visited[x][y]);
}

// Recursive function to find the path using DFS
bool solveMazeUtil(int maze[ROW][COL], int visited[ROW][COL], int x, int y, int path[ROW][COL]) {
    // Base case: if we reach the bottom right corner of the maze
    if (x == ROW - 1 && y == COL - 1) {
        path[x][y] = 1; // Mark the cell in the path
        return true;
    }

    // Check if current position is valid
    if (isSafe(maze, visited, x, y)) {
        visited[x][y] = true; // Mark x, y as visited
        path[x][y] = 1; // Mark x, y in the path

        // Try all possible directions from current position
        for (int i = 0; i < 4; i++) {
            int newX = x + rowDir[i];
            int newY = y + colDir[i];

            if (solveMazeUtil(maze, visited, newX, newY, path)) {
                return true; // Path found
            }
        }

        // Backtrack if no direction worked
        path[x][y] = 0; // Unmark the cell as part of the path
        visited[x][y] = false; // Unmark as visited
    }
    return false; // No path found
}

// Function to solve the maze
void solveMaze(int maze[ROW][COL]) {
    int visited[ROW][COL] = { false }; // Keep track of visited cells
    int path[ROW][COL] = { 0 }; // To store the solution path

    if (solveMazeUtil(maze, visited, 0, 0, path)) {
        printf("Path to solve the maze is:\n");
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (path[i][j] == 1) {
                    printf("1 ");
                } else {
                    printf("0 ");
                }
            }
            printf("\n");
        }
    } else {
        printf("No path exists through the maze.\n");
    }
}

// Main function to execute the maze solver
int main() {
    // A sample maze represented by a 2D array
    int maze[ROW][COL] = {
        { 1, 0, 0, 1, 0, 0, 0, 1, 1, 1 },
        { 1, 1, 0, 1, 1, 1, 0, 0, 0, 1 },
        { 0, 1, 0, 0, 0, 1, 1, 1, 0, 1 },
        { 1, 1, 1, 0, 1, 0, 0, 0, 1, 1 },
        { 0, 0, 0, 1, 1, 1, 1, 1, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 1, 0, 1, 1 },
        { 0, 0, 1, 1, 1, 0, 1, 1, 0, 1 },
        { 1, 1, 1, 0, 0, 0, 0, 1, 1, 1 },
        { 1, 0, 0, 1, 1, 1, 1, 1, 0, 1 }
    };

    // Call function to solve the maze
    solveMaze(maze);

    return 0;
}