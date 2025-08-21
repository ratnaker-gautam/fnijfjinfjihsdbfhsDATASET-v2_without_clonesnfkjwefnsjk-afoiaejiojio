//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void printMaze(char maze[][10], int n, int x, int y, int path[][10]);
int isSafe(char maze[][10], int n, int x, int y);
void printPath(int path[][10], int n);

#define N 10 // Dimension of the maze

int main() {
    // Maze representation (0 for path, 1 for wall)
    char maze[N][10] = {
        {'0', '1', '0', '0', '0', '0', '0', '1', '0', '0'},
        {'0', '1', '0', '1', '1', '1', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '0', '0', '0', '1', '0', '1'},
        {'1', '1', '0', '1', '0', '1', '1', '1', '0', '0'},
        {'0', '0', '0', '0', '0', '0', '0', '1', '0', '1'},
        {'1', '1', '1', '1', '1', '0', '1', '1', '0', '1'},
        {'0', '0', '0', '0', '1', '0', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '1', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '1', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '0', '0', '0', '0'}};

    int path[N][10] = {0}; // Path taken to reach exit
    printf("Maze Solving:\n");
    
    // Function to print maze solution
    printMaze(maze, N, 0, 0, path);

    return 0;
}

// Function to check if it's safe to go to (x, y)
int isSafe(char maze[][10], int n, int x, int y) {
    // Check bounds and if the cell is free
    return (x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == '0');
}

// Recursive function to solve the maze using backtracking
void printMaze(char maze[][10], int n, int x, int y, int path[][10]) {
    // If (x, y) is the bottom-right cell, we've reached the destination
    if (x == n - 1 && y == n - 1) {
        path[x][y] = 1; // Mark the path
        printPath(path, n);
        return;
    }

    // Check if current position is valid
    if (isSafe(maze, n, x, y)) {
        // Mark x, y as part of the solution path
        path[x][y] = 1;

        // Move in the downward direction
        printMaze(maze, n, x + 1, y, path);
        
        // Move in the right direction
        printMaze(maze, n, x, y + 1, path);

        // If neither forward or downward works out, we backtrack: unmark x, y
        path[x][y] = 0;
    }
}

// Function to print the path taken
void printPath(int path[][10], int n) {
    printf("Path to exit found:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(path[i][j]) {
                printf("(%d,%d) -> ", i, j);
            }
        }
    }
    printf("Exit reached!\n\n");
}