//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Dimensions of the maze
#define PATH ' ' // Define the passable path
#define WALL '#' // Define the wall
#define START 'S' // Start point
#define END 'E' // End point

// Function prototypes
void printMaze(char maze[N][N]);
int findPath(char maze[N][N], int x, int y);
int isSafe(char maze[N][N], int x, int y);
void initializeMaze(char maze[N][N]);

int main(void) {
    char maze[N][N];
    initializeMaze(maze);

    printf("Initial Maze Configuration:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("\nPath found:\n");
    } else {
        printf("\nNo path exists!\n");
    }

    printMaze(maze);
    return 0;
}

// Initialize the maze with walls, paths, start, and end points
void initializeMaze(char maze[N][N]) {
    char temp[N][N] = {
        {START, PATH, WALL, PATH, WALL},
        {WALL, PATH, WALL, PATH, WALL},
        {PATH, PATH, PATH, PATH, PATH},
        {WALL, WALL, WALL, WALL, PATH},
        {WALL, PATH, WALL, WALL, END}
    };

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            maze[i][j] = temp[i][j];
}

// Print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to find the path from start to end
int findPath(char maze[N][N], int x, int y) {
    // If (x,y) is outside the maze or not safe, return false
    if (!isSafe(maze, x, y)) {
        return 0; // Not safe
    }

    // If we've reached the end point, return true
    if (maze[x][y] == END) {
        return 1; // Path found
    }

    // Mark the current cell as part of the path
    maze[x][y] = '*';

    // Move in all four possible directions
    if (findPath(maze, x + 1, y)) return 1; // Down
    if (findPath(maze, x - 1, y)) return 1; // Up
    if (findPath(maze, x, y + 1)) return 1; // Right
    if (findPath(maze, x, y - 1)) return 1; // Left

    // Backtrack: unmark the cell if no path found
    maze[x][y] = PATH;
    return 0; // No path found
}

// Check if the cell (x,y) is safe to visit
int isSafe(char maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == PATH || maze[x][y] == END));
}