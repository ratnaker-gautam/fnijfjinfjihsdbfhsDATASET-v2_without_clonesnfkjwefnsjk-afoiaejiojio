//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100
#define N 5

// Directions
int rowDir[] = { -1, 0, 1, 0 }; // Up, Right, Down, Left
int colDir[] = { 0, 1, 0, -1 };

// Maze structure
typedef struct {
    int x;
    int y;
} Point;

// Maze representation
int maze[N][N] = {
    { 1, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 0 },
    { 0, 0, 0, 1, 0 },
    { 0, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 1 }
};

// Function prototypes
bool isSafe(int maze[N][N], int x, int y, bool visited[N][N]);
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);

// Main function
int main() {
    int sol[N][N] = { { 0 } };
    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("No solution exists\n");
    } else {
        printSolution(sol);
    }
    return 0;
}

// Check if (x,y) is a valid move
bool isSafe(int maze[N][N], int x, int y, bool visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1 && !visited[x][y]);
}

// Recursive utility to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // Base case: if (x,y) is the goal
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y, sol)) {
        // Mark x,y as part of solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        for (int dir = 0; dir < 4; dir++) {
            int newX = x + rowDir[dir];
            int newY = y + colDir[dir];

            if (solveMazeUtil(maze, newX, newY, sol)) {
                return true;
            }
        }

        // Backtrack
        sol[x][y] = 0;
        return false;
    }
    return false;
}

// Print the solution matrix
void printSolution(int sol[N][N]) {
    printf("Solution path through the maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}