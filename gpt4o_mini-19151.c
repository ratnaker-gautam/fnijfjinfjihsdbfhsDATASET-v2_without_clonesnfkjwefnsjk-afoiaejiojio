//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    printf("Current Maze State:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("  #");
            else if (maze[i][j] == 9) 
                printf("  *"); // path marker
            else 
                printf("  .");
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the cell is valid
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && (maze[x][y] == 0));
}

// Recursive function to find the path in the maze
bool findPath(int maze[N][N], int x, int y) {
    // Check if it is the destination
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = 9; // mark the path
        printMaze(maze);
        return true;
    }

    // Check if it is safe to proceed
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        maze[x][y] = 9;
        printMaze(maze); // Print current state

        // Move forward in x direction
        if (findPath(maze, x + 1, y)) {
            return true;
        }

        // If moving in x direction doesn't give the solution
        // then move down in y direction
        if (findPath(maze, x, y + 1)) {
            return true;
        }

        // If neither movement worked, backtrack
        maze[x][y] = 0; // unmark this cell
        printMaze(maze); // Print current state
        return false;
    }
    return false;
}

int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 1, 0},
        {0, 1, 0, 1, 1, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 1, 1, 0},
        {1, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 0, 1, 1, 0, 1, 0, 1, 1, 1},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0}
    };

    printf("Starting the Maze Route Finder...\n\n");
    printMaze(maze); // Print initial maze state

    if (!findPath(maze, 0, 0)) {
        printf("No path found!\n");
    } else {
        printf("Path found successfully!\n");
    }

    return 0;
}