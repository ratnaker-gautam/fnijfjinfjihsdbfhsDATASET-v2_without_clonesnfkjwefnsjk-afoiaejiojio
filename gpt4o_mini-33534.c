//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define N 8

// Maze representation: 0 - Path, 1 - Wall
int maze[N][N] = {
    {0, 1, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 0, 1, 0, 1},
    {0, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 0, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 0}
};

// Directions array to simplify movement in the maze
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Function prototypes
void printMaze();
int isSafe(int x, int y);
int solveMaze(int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);

int main() {
    printf("Welcome to the Mystical Maze Journey!\n");
    printf("You must navigate through walls and tricky paths!\n");
    printf("\nHere's your enchanted maze:\n");

    printMaze();

    int solution[N][N] = { {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0}, 
                           {0, 0, 0, 0, 0, 0, 0, 0} };

    if (solveMaze(0, 0, solution) == 0) {
        printf("No path through the maze could be found!\n");
    } else {
        printf("Huzzah! The magic path has been unveiled:\n");
        printSolution(solution);
    }

    return 0;
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("██ ");
            else
                printf("   ");
        }
        printf("\n");
    }
}

// Function to check if it is safe to go to cell (x, y)
int isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Function to solve the maze using backtracking
int solveMaze(int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner of the maze, return true
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(x, y) == 1) {
        sol[x][y] = 1; // Mark this cell as part of the solution

        // Move forward in the x direction
        if (solveMaze(x + 1, y, sol) == 1)
            return 1;

        // If moving in x doesn't lead to a solution, move down in y
        if (solveMaze(x, y + 1, sol) == 1)
            return 1;

        // If moving in y doesn't lead to a solution, move back
        sol[x][y] = 0; // Backtrack
        return 0;
    }
    return 0;
}

// Function to print the solution
void printSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1)
                printf(" * ");
            else
                printf("   ");
        }
        printf("\n");
    }
}