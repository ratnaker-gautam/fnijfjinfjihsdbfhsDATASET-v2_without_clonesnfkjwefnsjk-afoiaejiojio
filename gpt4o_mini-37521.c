//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Maze representation
int maze[N][N] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

// Utility to print the maze
void printMaze(int maze[N][N]) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("█ ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Check if the position is valid and open
int isValidMove(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path in the maze
int solveMaze(int x, int y, int sol[N][N]) {
    // If (x, y) is the goal position
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1; 
        return 1;
    }

    // Check if it's a valid move
    if (isValidMove(x, y)) {
        sol[x][y] = 1; // Mark as part of solution

        // Move forward in x direction
        if (solveMaze(x + 1, y, sol)) {
            return 1;
        }

        // If moving in x direction didn't work, move down in y direction
        if (solveMaze(x, y + 1, sol)) {
            return 1;
        }

        // Backtrack
        sol[x][y] = 0;
        return 0;
    }

    return 0;
}

int main() {
    int sol[N][N] = {0}; // Solution matrix initialized to 0

    printf("Maze:\n");
    printMaze(maze);
    
    if (solveMaze(0, 0, sol)) {
        printf("\nSolution Found:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (sol[i][j] == 1) {
                    printf("• ");
                } else {
                    if (maze[i][j] == 1) {
                        printf("█ ");
                    } else {
                        printf("  ");
                    }
                }
            }
            printf("\n");
        }
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}