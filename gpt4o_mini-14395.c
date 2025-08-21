//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10  // Size of the maze

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == '1') {
                printf("##");  // Wall
            } else if (maze[i][j] == '0') {
                printf("  ");  // Path
            } else if (maze[i][j] == 'P') {
                printf("[]");  // Current position
            } else if (maze[i][j] == 'E') {
                printf("!!");  // Exit
            }
        }
        printf("\n");
    }
}

// Function to check if a position is valid
bool isSafe(int x, int y, char maze[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != '1');
}

// Recursive function to find the path
bool solveMaze(char maze[N][N], int x, int y) {
    // Base case: If (x, y) is the exit
    if (maze[x][y] == 'E') {
        return true;
    }

    // Check if we can move to the current cell
    if (isSafe(x, y, maze)) {
        // Mark the cell as part of the solution path
        maze[x][y] = 'P';

        // Move forward in the x direction
        if (solveMaze(maze, x + 1, y)) {
            return true;
        }

        // Move down in the y direction
        if (solveMaze(maze, x, y + 1)) {
            return true;
        }

        // Move backward in the x direction
        if (solveMaze(maze, x - 1, y)) {
            return true;
        }

        // Move up in the y direction
        if (solveMaze(maze, x, y - 1)) {
            return true;
        }

        // Unmark this cell (backtracking)
        maze[x][y] = '0';
    }
    return false;
}

// Entry Point
int main() {
    // Create a maze with walls and paths
    char maze[N][N] = {
        {'0', '1', '0', '0', '0', '1', '0', '1', '0', '0'},
        {'0', '1', '0', '1', '1', '1', '0', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '1'},
        {'0', '1', '1', '1', '0', '1', '1', '1', '0', '0'},
        {'0', '0', '0', '0', '0', '0', '0', '1', '0', 'E'},
        {'1', '1', '1', '1', '1', '1', '0', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '1', '1', '1', '0'}
    };

    // Set the starting position
    maze[0][0] = '0';  // Start point

    printf("Original Maze:\n");
    printMaze(maze);
    
    // Check if a solution exists from the starting point (0,0)
    if (solveMaze(maze, 0, 0)) {
        printf("\nMaze Solved!\n");
    } else {
        printf("\nNo Solution Exists!\n");
    }

    // Print the maze with the path found
    printMaze(maze);
    
    return 0;
}