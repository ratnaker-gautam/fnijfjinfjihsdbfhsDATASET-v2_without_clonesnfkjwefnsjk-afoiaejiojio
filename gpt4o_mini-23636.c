//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

// Function prototypes
void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]);
int findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int sol[MAZE_SIZE][MAZE_SIZE]);

// Directions to move in the maze
int directions[4][2] = {
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1},  // Left
    {-1, 0}   // Up
};

// Utility function to check if the current position is valid
int isSafe(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == '0');
}

// Function to print the maze representation
void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to find the path in the maze
int findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int sol[MAZE_SIZE][MAZE_SIZE]) {
    // Base case: If we reached the bottom-right corner
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        sol[x][y] = 1;  // Mark the solution path
        return 1;
    }

    // Check if the current position is valid and safe
    if (isSafe(maze, x, y)) {
        // Mark the current cell in the solution path
        sol[x][y] = 1;

        // Explore all possible directions (Right, Down, Left, Up)
        for (int dir = 0; dir < 4; dir++) {
            int nextX = x + directions[dir][0];
            int nextY = y + directions[dir][1];

            // Move to the next cell recursively
            if (findPath(maze, nextX, nextY, sol)) {
                return 1;  // Path found
            }
        }

        // If no direction leads to a solution, backtrack
        sol[x][y] = 0;  // Unmark this cell
    }
    return 0;  // No path found
}

// Main function to set up the maze and trigger the path finding
int main() {
    // Creating a maze
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        {'0', '1', '0', '0', '0', '1', '0', '1', '0', '0'},
        {'0', '1', '0', '1', '0', '1', '0', '1', '1', '0'},
        {'0', '0', '0', '1', '0', '0', '0', '0', '1', '0'},
        {'1', '1', '0', '1', '1', '1', '1', '0', '1', '0'},
        {'0', '0', '0', '0', '0', '0', '1', '0', '1', '1'},
        {'0', '1', '1', '1', '1', '0', '1', '0', '0', '0'},
        {'0', '0', '0', '0', '0', '0', '1', '1', '1', '0'},
        {'1', '1', '1', '1', '1', '0', '0', '0', '0', '0'},
        {'0', '0', '0', '1', '0', '1', '1', '1', '1', '1'},
        {'0', '1', '0', '0', '0', '0', '0', '0', '0', '0'},   
    };

    int sol[MAZE_SIZE][MAZE_SIZE] = {0};  // Solution matrix initialized to 0

    printf("Maze:\n");
    printMaze(maze);

    // Try to find the path from the top-left corner (0,0) to the bottom-right corner (9,9)
    if (findPath(maze, 0, 0, sol)) {
        printf("\nPath found:\n");
        printMaze(sol); // Print the solution path as 1's in the maze
    } else {
        printf("\nNo path found in the maze!\n");
    }

    return 0;
}