//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Define the maze dimension as N x N

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" * "); // Path
            else
                printf("   "); // Wall
        }
        printf("\n");
    }
}

// Function to find the path in the maze using backtracking
int findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // Check if we have reached the destination
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if the current move is valid
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1) {
        // Mark the current cell as part of the solution path
        solution[x][y] = 1;

        // Move down in the maze
        if (findPath(maze, x + 1, y, solution))
            return 1;

        // Move right in the maze
        if (findPath(maze, x, y + 1, solution))
            return 1;

        // Move up in the maze
        if (findPath(maze, x - 1, y, solution))
            return 1;

        // Move left in the maze
        if (findPath(maze, x, y - 1, solution))
            return 1;

        // If none of the above moves work out, backtrack: unmark this cell
        solution[x][y] = 0;
    }
    return 0; // No valid path found
}

// Main program to execute the maze-solving algorithm
int main() {
    // A sample maze
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 1}
    };

    int solution[N][N] = {0}; // Solution matrix to store the path

    printf("Original Maze:\n");
    printMaze(maze);

    // Start solving the maze from the top-left corner
    if (findPath(maze, 0, 0, solution)) {
        printf("\nPath through the Maze:\n");
        printMaze(solution);
    } else {
        printf("\nNo path found in the maze.\n");
    }

    return 0;
}