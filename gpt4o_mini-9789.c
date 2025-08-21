//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: introspective
#include <stdio.h>
#include <stdbool.h>

#define MAZE_SIZE 5

// Maze representation
int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1, 0, 0, 0, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1}
};

// Directions for movement: right, down, left, up
int rowMove[] = {0, 1, 0, -1};
int colMove[] = {1, 0, -1, 0};

// Function declarations
bool isSafe(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y);
bool findRoute(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]);

// Function to print the maze with the solution path
void printSolution(int solution[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (solution[i][j] == 1)
                printf(" * "); // Part of the solution path
            else
                printf(" . "); // No part of the solution path
        }
        printf("\n");
    }
}

// Check if the next move is valid
bool isSafe(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0) && (x < MAZE_SIZE) && (y >= 0) && (y < MAZE_SIZE) && (maze[x][y] == 1);
}

// Recursive function to find the route
bool findRoute(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]) {
    // Base case: when the destination (bottom-right corner) is reached
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        solution[x][y] = 1; // mark the solution path
        return true;
    }

    // Check if this cell is a valid move
    if (isSafe(maze, x, y)) {
        // Mark this cell as part of the solution path
        solution[x][y] = 1;

        // Move in each direction: right, down, left, up
        for (int dir = 0; dir < 4; dir++) {
            int nextX = x + rowMove[dir];
            int nextY = y + colMove[dir];

            // Recursive call
            if (findRoute(maze, nextX, nextY, solution))
                return true;
        }

        // If none of the moves worked out, backtrack
        solution[x][y] = 0; // Unmark this cell
    }

    return false; // No route found
}

int main() {
    int solution[MAZE_SIZE][MAZE_SIZE] = {0}; // Solution matrix initialized to 0

    printf("Maze:\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }

    if (findRoute(maze, 0, 0, solution)) {
        printf("\nSolution Path:\n");
        printSolution(solution);
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}