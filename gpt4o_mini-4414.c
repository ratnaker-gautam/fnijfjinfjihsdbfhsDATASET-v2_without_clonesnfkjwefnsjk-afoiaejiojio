//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Define the size of the maze
#define PATH '1' // Path representation
#define WALL '0' // Wall representation
#define VISITED '.' // Visited path representation

// Function prototypes
void printMaze(char maze[N][N]);
int solveMaze(char maze[N][N], int x, int y);

// Main function
int main() {
    // Maze representation (N x N)
    char maze[N][N] = {
        { '1', '1', '0', '1', '1' },
        { '1', '0', '1', '0', '1' },
        { '1', '0', '1', '1', '1' },
        { '1', '0', '0', '0', '1' },
        { '1', '1', '1', '0', '1' }
    };

    // Print the original maze
    printf("Original Maze:\n");
    printMaze(maze);

    // Solve the maze using backtracking
    if (solveMaze(maze, 0, 0)) {
        printf("\nPath to exit:\n");
        printMaze(maze);
    } else {
        printf("\nNo path to exit found!\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to solve the maze using backtracking
int solveMaze(char maze[N][N], int x, int y) {
    // If (x,y) is outside of maze bounds
    if (x < 0 || y < 0 || x >= N || y >= N) {
        return 0;
    }
    // If we have reached the end of the maze
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = VISITED; // Mark as visited
        return 1;
    }
    // If the cell is a wall or already visited
    if (maze[x][y] == WALL || maze[x][y] == VISITED) {
        return 0;
    }
    
    // Mark this cell as visited
    maze[x][y] = VISITED;

    // Move in all four directions: down, right, up, left
    if (solveMaze(maze, x + 1, y) || // Down
        solveMaze(maze, x, y + 1) || // Right
        solveMaze(maze, x - 1, y) || // Up
        solveMaze(maze, x, y - 1)) {  // Left
        return 1;
    }

    // Backtrack: unmark this cell
    maze[x][y] = PATH;
    return 0;
}