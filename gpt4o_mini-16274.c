//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Defining constants for different symbols in the maze
#define PATH '.'
#define WALL '#'
#define START 'S'
#define EXIT 'E'

// Function to print the maze
void printMaze(char maze[N][N], int path[N][N]) {
    printf("\nCurrent Maze Configuration:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf("* "); // Mark the path with '*'
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to find if a cell is valid
int isValidMove(int x, int y, char maze[N][N], int path[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != WALL && path[x][y] == 0);
}

// Recursive function to find the path
int findPath(char maze[N][N], int path[N][N], int x, int y, int exitX, int exitY) {
    // Check if we have reached the exit
    if (x == exitX && y == exitY) {
        path[x][y] = 1; // Mark the exit in the path
        printMaze(maze, path);
        return 1; // Exit found
    }

    // Check for valid moves
    if (isValidMove(x, y, maze, path)) {
        path[x][y] = 1; // Mark this cell as part of the path

        // Try moving in each direction: right, down, left, up
        if (findPath(maze, path, x, y + 1, exitX, exitY) || // Move right
            findPath(maze, path, x + 1, y, exitX, exitY) || // Move down
            findPath(maze, path, x, y - 1, exitX, exitY) || // Move left
            findPath(maze, path, x - 1, y, exitX, exitY)) { // Move up
            return 1; // Path found
        }

        // Backtrack and unmark this cell
        path[x][y] = 0;
    }
    return 0; // No path found from this cell
}

// Main function
int main() {
    char maze[N][N] = {
        {START, PATH, WALL, PATH, EXIT},
        {WALL, PATH, WALL, PATH, WALL},
        {WALL, PATH, PATH, PATH, WALL},
        {PATH, WALL, WALL, PATH, WALL},
        {PATH, PATH, PATH, PATH, PATH}
    };

    int path[N][N] = {0}; // Initialize the path array

    // Starting coordinates and exit coordinates
    int startX = 0, startY = 0;
    int exitX = 0, exitY = 4;

    // Attempt to find the path
    if (!findPath(maze, path, startX, startY, exitX, exitY)) {
        printf("Oh no! There is no path from start to exit. 😢\n");
    } else {
        printf("Hip hip hooray! A path has been found! 🎉\n");
    }

    return 0;
}