//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze
#define PATH '1' // Valid path in the maze
#define WALL '0' // Wall in the maze
#define VISITED '*' // Visited path marker

// Function prototypes
void printMaze(char maze[N][N]);
int findPath(char maze[N][N], int x, int y);

// Test maze definition
char maze[N][N] = {
    {'1', '0', '1', '1', '1', '0', '0', '1', '1', '1'},
    {'1', '0', '1', '0', '0', '0', '1', '0', '0', '1'},
    {'1', '1', '1', '0', '1', '1', '1', '0', '1', '1'},
    {'0', '0', '1', '0', '1', '0', '0', '0', '1', '0'},
    {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '1'},
    {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '1'},
    {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
    {'1', '0', '0', '0', '0', '0', '0', '0', '1', '1'}
};

// Print the current state of the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Recursive function to find the path through the maze
int findPath(char maze[N][N], int x, int y) {
    // Check if x and y are out of bounds
    if (x < 0 || y < 0 || x >= N || y >= N) {
        return 0;
    }

    // Check if the path is valid, and not visited
    if (maze[x][y] == WALL || maze[x][y] == VISITED) {
        return 0;
    }

    // If it's the exit (bottom-right corner)
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = VISITED; // Mark the exit as visited
        return 1;
    }

    // Mark the current cell as visited
    maze[x][y] = VISITED;

    // Explore the four possible directions
    if (findPath(maze, x + 1, y) || // Down
        findPath(maze, x - 1, y) || // Up
        findPath(maze, x, y + 1) || // Right
        findPath(maze, x, y - 1)) { // Left
        return 1;
    }

    // Unmark the cell if there is no way through
    maze[x][y] = PATH;
    return 0;
}

int main() {
    printf("Original Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("Path through the maze found:\n");
        printMaze(maze);
    } else {
        printf("No path exists through the maze.\n");
    }

    return 0;
}