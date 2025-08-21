//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze
#define PATH '.'
#define WALL '#'
#define VISITED '*'

// Maze representation
char maze[N][N] = {
    {PATH, WALL, PATH, PATH, PATH},
    {PATH, WALL, PATH, WALL, PATH},
    {PATH, PATH, PATH, WALL, PATH},
    {WALL, WALL, PATH, WALL, PATH},
    {PATH, PATH, PATH, PATH, PATH}
};

// Directions for navigating the maze
int rowDir[] = {0, 1, 0, -1}; // Right, Down, Left, Up
int colDir[] = {1, 0, -1, 0};

void printMaze() {
    printf("Current Maze State:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to find the path
int findPath(int x, int y) {
    // Base cases
    if (x < 0 || x >= N || y < 0 || y >= N) return 0; // Out of bounds
    if (maze[x][y] == WALL || maze[x][y] == VISITED) return 0; // Hit a wall or already visited
    if (x == N - 1 && y == N - 1) { // Found the exit
        maze[x][y] = VISITED; // Mark the exit
        return 1;
    }

    maze[x][y] = VISITED; // Mark the cell as visited
    printMaze(); // Show the current state of the maze

    // Explore all directions
    for (int dir = 0; dir < 4; dir++) {
        if (findPath(x + rowDir[dir], y + colDir[dir])) {
            return 1; // Path found
        }
    }

    maze[x][y] = PATH; // Unmark this cell (backtrack)
    return 0; // No path found
}

int main() {
    printf("Welcome to the Maze Route Finder!\n");
    printf("Here is your maze:\n");
    printMaze();

    if (findPath(0, 0)) {
        printf("Path to the exit found!\n");
    } else {
        printf("No path to the exit exists.\n");
    }
    
    printf("Final Maze State:\n");
    printMaze();
    
    return 0;
}