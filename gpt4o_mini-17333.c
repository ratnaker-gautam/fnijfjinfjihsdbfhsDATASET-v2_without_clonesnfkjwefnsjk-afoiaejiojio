//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20

int maze[MAX][MAX] = {
    {1, 0, 1, 1, 1, 0, 1, 0, 0, 0},
    {1, 0, 1, 0, 1, 1, 1, 1, 0, 0},
    {1, 0, 1, 0, 0, 0, 0, 1, 1, 1},
    {1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
    {0, 0, 0, 1, 0, 1, 0, 0, 0, 1},
    {1, 1, 0, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 1, 1}
};

bool visited[MAX][MAX] = {false};

void printMaze() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (visited[i][j]) {
                printf(" * "); // Represent visited paths
            } else if (maze[i][j] == 1) {
                printf("   "); // Open path
            } else {
                printf(" X "); // Wall
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && maze[x][y] == 1 && !visited[x][y]);
}

bool solveMazeUtil(int x, int y) {
    // Destination found
    if (x == MAX - 1 && y == MAX - 1) {
        visited[x][y] = true;
        return true;
    }

    // Check if we can move to the current cell
    if (isSafe(x, y)) {
        visited[x][y] = true;  // Mark the cell as visited
        printMaze();  // Display the maze after visiting

        // Move in all four directions
        if (solveMazeUtil(x + 1, y)) { // Down
            return true;
        }
        if (solveMazeUtil(x, y + 1)) { // Right
            return true;
        }
        if (solveMazeUtil(x - 1, y)) { // Up
            return true;
        }
        if (solveMazeUtil(x, y - 1)) { // Left
            return true;
        }

        // Backtrack: unmark this cell (it was a wrong path)
        visited[x][y] = false;
    }
    
    return false; // No solution found
}

void solveMaze() {
    if (solveMazeUtil(0, 0)) {
        printf("Path to the exit found!\n");
    } else {
        printf("No exit found!\n");
    }
}

int main() {
    printf("Welcome to the Maze Solver!\n");
    printf("Let's find our way through the maze...\n\n");
    printMaze(); // Print the initial maze
    solveMaze();
    
    return 0;
}