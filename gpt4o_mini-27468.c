//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0)
                printf(" . ");
            else if (maze[i][j] == 1)
                printf(" # ");
            else
                printf(" * ");
        }
        printf("\n");
    }
}

// Function to check if a cell is valid for moving
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path
bool findPath(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner, the maze is solved
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 2; // Mark the solution path
        return true;
    }

    // Check if the current cell is valid
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution
        sol[x][y] = 2;

        // Move Down
        if (findPath(maze, x + 1, y, sol))
            return true;

        // Move Right
        if (findPath(maze, x, y + 1, sol))
            return true;

        // Backtrack: unmark this cell
        sol[x][y] = 0;
    }
    return false;
}

// Main function to execute the Maze Route Finder
int main() {
    int maze[N][N] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 1, 1, 0, 0, 0 },
        { 0, 0, 1, 1, 0 }
    };

    int sol[N][N] = { {0} }; // Solution matrix initialized to 0

    printf("The Original Maze:\n");
    printMaze(maze);
    
    if (findPath(maze, 0, 0, sol)) {
        printf("\nThe path through the maze is as follows:\n");
        printMaze(sol);
    } else {
        printf("\nNo path exists in the maze.\n");
    }

    return 0;
}