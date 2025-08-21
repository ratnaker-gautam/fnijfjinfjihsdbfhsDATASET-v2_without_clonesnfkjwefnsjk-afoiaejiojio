//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdbool.h>

#define N 10

void printMaze(int maze[N][N], int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1) {
                printf("1 "); // Part of the solution path
            } else {
                printf("0 "); // Not part of the solution path
            }
        }
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

bool mazeRouteUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x,y) is the bottom-right corner, return true
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;  // Mark the solution path
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x,y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (mazeRouteUtil(maze, x + 1, y, sol)) {
            return true;
        }

        // If moving in x direction doesn't give a solution then 
        // Move down in y direction
        if (mazeRouteUtil(maze, x, y + 1, sol)) {
            return true;
        }

        // If none of the above movements work then 
        // BACKTRACK: unmark x,y as part of solution path
        sol[x][y] = 0;
        return false;
    }
    return false;
}

bool mazeRoute(int maze[N][N]) {
    int sol[N][N] = { { 0 } };  // Create a solution matrix 

    // Call utility function to solve the maze
    if (mazeRouteUtil(maze, 0, 0, sol) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(maze, sol); // Print the solution
    return true;
}

int main() {
    int maze[N][N] = {
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 0, 1, 1, 1, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0, 1, 1, 0 },
        { 0, 1, 1, 1, 1, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 1, 0, 1, 1, 0 },
        { 0, 1, 1, 1, 0, 1, 1, 1, 0, 0 },
        { 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 1, 1, 1, 0, 0, 1 }
    };

    // Find and print the maze route
    mazeRoute(maze);

    return 0;
}