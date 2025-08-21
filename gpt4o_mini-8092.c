//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Function prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);
bool solveMaze(int maze[N][N]);

int main() {
    // Let's define our maze here!
    int maze[N][N] = {
        { 1, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 0 },
        { 0, 1, 0, 0, 0 },
        { 0, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 1 }
    };

    printf("Welcome to the Maze Route Finder!\n");
    printf("Here is the maze we will explore:\n");
    printMaze(maze);

    if (solveMaze(maze)) {
        printf("Hooray! A route has been found through the maze!\n");
    } else {
        printf("Alas! No route exists through the maze. Better luck next time!\n");
    }

    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a position is safe to step into
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// The main function that solves the maze using DFS
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the destination
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1; // mark as part of solution path
        return true;
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution)) {
            return true;
        }

        // If moving in the x direction doesn't give a solution
        // then move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, solution)) {
            return true;
        }

        // If moving in y direction doesn't give a solution
        // then backtrack
        solution[x][y] = 0; // unmark this cell
        return false;
    }
    
    return false;
}

// Function to solve the maze and find the route
bool solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0 }, 
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 }, 
                           { 0, 0, 0, 0, 0 } };

    if (!solveMazeUtil(maze, 0, 0, solution)) {
        return false;
    }

    printf("Here is the path through the maze:\n");
    printMaze(solution); // display the solution path
    return true;
}