//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdbool.h>

#define N 5

// Function prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);

// Function to print the solution
void printSolution(int solution[N][N]) {
    printf("\n** Happy Solution Found! **\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf(" %d ", solution[i][j]);
        printf("\n");
    }
}

// Function to check if x and y are in the maze and are safe
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Function to solve the maze using backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // Check if we have reached the destination
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        solution[x][y] = 1;  // Mark as part of the solution

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return true;

        // If moving in x direction didn't work, move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return true;

        // If none of the above movements work, backtrack
        solution[x][y] = 0;  // Mark as not part of the solution
        return false;
    }

    return false;
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0 },
                            { 0, 0, 0, 0, 0 },
                            { 0, 0, 0, 0, 0 },
                            { 0, 0, 0, 0, 0 },
                            { 0, 0, 0, 0, 0 } };

    if (!solveMazeUtil(maze, 0, 0, solution)) {
        printf("\nOh no! There seems to be no path!\n");
        return; // No solution found
    }

    printSolution(solution);
}

// Helper to create a joyful maze
void createMaze(int maze[N][N]) {
    int tempMaze[N][N] = { { 0, 1, 0, 0, 0 },
                           { 0, 1, 1, 1, 0 },
                           { 0, 0, 0, 1, 0 },
                           { 1, 1, 0, 0, 0 },
                           { 0, 0, 0, 1, 0 } };

    // Copy tempMaze to maze
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            maze[i][j] = tempMaze[i][j];

    printf("Here is your maze:\n");
    printMaze(maze);
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf(" %d ", maze[i][j]);
        printf("\n");
    }
}

int main() {
    printf("🌟 Welcome to the Happy Maze Route Finder! 🌟\n");
    int maze[N][N];
    createMaze(maze);
    solveMaze(maze);
    printf("\n🎉 Thank you for using the Happy Maze Route Finder! 🎉\n");
    return 0;
}