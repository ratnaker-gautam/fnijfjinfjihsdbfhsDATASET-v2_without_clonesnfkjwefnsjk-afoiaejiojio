//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Function to display the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the position is valid
int isSafe(int x, int y, char maze[N][N]) {
    return (x >= 0 && y >= 0 && x < N && y < N && maze[x][y] == '0');
}

// Function to solve the maze using backtracking
int solveMaze(char maze[N][N], int x, int y, char solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = '1';
        return 1; // If the destination is reached
    }

    if (isSafe(x, y, maze)) {
        solution[x][y] = '1'; // Mark this cell as part of the solution

        // Move forward in the x direction
        if (solveMaze(maze, x + 1, y, solution))
            return 1;

        // If moving in x direction doesn't lead to a solution,
        // then move down in the y direction
        if (solveMaze(maze, x, y + 1, solution))
            return 1;

        // If none of the above movements work, then backtrack
        solution[x][y] = '0';
    }
    return 0; // No solution found
}

// Main function
int main() {
    char maze[N][N] = {
        {'0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '0'},
        {'0', '0', '0', '1', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '0', '1', '0'}
    };

    char solution[N][N] = {
        {'0', '0', '0', '0', '0'},
        {'0', '0', '0', '0', '0'},
        {'0', '0', '0', '0', '0'},
        {'0', '0', '0', '0', '0'},
        {'0', '0', '0', '0', '0'}
    };

    printf("Maze:\n");
    printMaze(maze);

    if (solveMaze(maze, 0, 0, solution)) {
        printf("\nSolution:\n");
        printMaze(solution);
    } else {
        printf("No solution found!\n");
    }

    return 0;
}