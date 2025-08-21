//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Directions: up, down, left, right
int dirX[] = {-1, 1, 0, 0};
int dirY[] = {0, 0, -1, 1};

// Maze representation
int maze[N][N] = {
    {1, 0, 0, 0, 0},
    {1, 1, 1, 0, 0},
    {0, 0, 1, 1, 0},
    {0, 1, 0, 1, 1},
    {0, 0, 0, 0, 1}  // Exit is at (4, 4)
};

void printMaze(int maze[N][N], int solution[N][N]) {
    printf("Maze with solution:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (solution[i][j] == 1)
                printf(" * "); // Path
            else if (maze[i][j] == 1)
                printf("   "); // Open path
            else
                printf(" # "); // Wall
        }
        printf("\n");
    }
}

int isSafe(int x, int y, int maze[N][N], int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && 
            maze[x][y] == 1 && visited[x][y] == 0);
}

int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N], int visited[N][N]) {
    // If (x, y) is the bottom-right cell, return true
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if current position is safe and hasn't been visited
    if (isSafe(x, y, maze, visited)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;
        visited[x][y] = 1;

        // Move in all directions: up, down, left, right
        for (int i = 0; i < 4; i++) {
            if (solveMazeUtil(maze, x + dirX[i], y + dirY[i], solution, visited))
                return 1;
        }

        // If none of the moves work out, backtrack
        solution[x][y] = 0;
        visited[x][y] = 0;
    }

    return 0;
}

void solveMaze(int maze[N][N]) {
    int solution[N][N] = {0}; // Solution path
    int visited[N][N] = {0};  // Visited cells

    if (!solveMazeUtil(maze, 0, 0, solution, visited)) {
        printf("No solution exists\n");
        return;
    }

    printMaze(maze, solution);
}

int main() {
    printf("Input Maze:\n");
    printMaze(maze, (int[N][N]) {0}); // Print the maze without a solution path
    solveMaze(maze);
    return 0;
}