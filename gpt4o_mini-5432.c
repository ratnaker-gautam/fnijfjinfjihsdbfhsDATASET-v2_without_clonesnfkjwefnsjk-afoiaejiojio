//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 5

// Function prototypes
bool isSafe(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y);
bool findPath(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]);
void printSolution(int solution[MAZE_SIZE][MAZE_SIZE]);

int main() {
    // Create a maze represented as a 2D array
    int maze[MAZE_SIZE][MAZE_SIZE] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };

    // Solution matrix
    int solution[MAZE_SIZE][MAZE_SIZE] = { {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0},
                                            {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0},
                                            {0, 0, 0, 0, 0} };

    // Start at the top left corner (0,0)
    if (findPath(maze, 0, 0, solution)) {
        printSolution(solution);
    } else {
        printf("No path found!\n");
    }

    return 0;
}

// Function to check if (x,y) is a valid cell
bool isSafe(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == 1);
}

// Function to solve the maze using backtracking
bool findPath(int maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int solution[MAZE_SIZE][MAZE_SIZE]) {
    // If (x,y) is the bottom right corner, mark it and return true
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move forward in the x direction
        if (findPath(maze, x + 1, y, solution)) {
            return true;
        }

        // If moving in x direction doesn't lead to a solution
        // then move down in the y direction
        if (findPath(maze, x, y + 1, solution)) {
            return true;
        }

        // If none of the above movements work then backtrack
        solution[x][y] = 0;  // Unmark this cell
        return false;
    }

    return false;
}

// Function to print the solution matrix
void printSolution(int solution[MAZE_SIZE][MAZE_SIZE]) {
    printf("The path through the maze is:\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}