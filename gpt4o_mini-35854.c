//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define ROW 5
#define COL 5

// to check if a cell is valid
int isSafe(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 1);
}

// A utility function to print the solution matrix
void printSolution(int solution[ROW][COL]) {
    printf("Solution Path:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Utility function to solve the maze using Backtracking
int solveMazeUtil(int maze[ROW][COL], int x, int y, int solution[ROW][COL]) {
    // If we reach the bottom right corner, return true
    if (x == ROW - 1 && y == COL - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        solution[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution)) {
            return 1;
        }

        // If moving in the x direction doesn't work, move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, solution)) {
            return 1;
        }

        // If none of the above movements work then BACKTRACK
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// The function to solve the maze problem
int solveMaze(int maze[ROW][COL]) {
    int solution[ROW][COL] = { { 0, 0, 0, 0, 0 }, 
                                { 0, 0, 0, 0, 0 }, 
                                { 0, 0, 0, 0, 0 }, 
                                { 0, 0, 0, 0, 0 }, 
                                { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("No solution found!\n");
        return 0;
    }

    printSolution(solution);
    return 1;
}

// Driver program to test above functions
int main() {
    // Let's create a shocking and chaotic maze!
    int maze[ROW][COL] = { { 1, 0, 0, 0, 0 },
                           { 1, 1, 0, 1, 0 },
                           { 0, 1, 0, 0, 0 },
                           { 0, 1, 1, 1, 1 },
                           { 0, 0, 0, 0, 1 } };

    printf("Maze Structure:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }

    // Start finding a path through the maze!
    int foundPath = solveMaze(maze);
  
    if (!foundPath) {
        printf("In the depths of confusion, no path could muster!\n");
    }

    return 0;
}