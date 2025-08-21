//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#define N 10  // Maze size

// Maze representation
int maze[N][N] = {
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 0, 1, 1, 1},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 1, 1, 1, 1, 1}
};

// Directions for movement
int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // Right, Down, Left, Up

// Function declarations
void printMaze();
int solveMaze(int x, int y);
void initializeMaze();

int main() {
    printf("Welcome to the Maze Route Finder!\n");
    initializeMaze();
    printf("Here's the maze representation (1 = path, 0 = wall):\n");
    printMaze();

    int startX = 0, startY = 0;  // Starting point
    if (solveMaze(startX, startY)) {
        printf("Successfully found a route through the maze!\n");
    } else {
        printf("No route found, oh no! The maze is unpassable!\n");
    }
    
    return 0;
}

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int solveMaze(int x, int y) {
    // Check for bounds and obstacles
    if (x < 0 || x >= N || y < 0 || y >= N || maze[x][y] == 0) {
        return 0; // Out of bounds or hitting a wall
    }

    if (x == N - 1 && y == N - 1) {
        maze[x][y] = 2; // Mark the exit
        return 1; // Reached the exit!
    }

    // Mark the current path
    maze[x][y] = 2;

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        if (solveMaze(x + dir[i][0], y + dir[i][1])) {
            return 1; // Path found!
        }
    }

    // Unmark the path if no route is found
    maze[x][y] = 1;
    return 0; // No route found
}

void initializeMaze() {
    // If you ever want to modify the maze, do it here!
    // Currently, the maze is hardcoded.
    // Call this function if you want to add features in the future
    // like dynamically creating or loading a maze.
}