//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Dimensions of the maze

// Define movement directions (up, down, left, right)
int row[] = { -1, 1, 0, 0 };
int col[] = { 0, 0, -1, 1 };

// Function to display the maze
void displayMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0)
                printf(" . "); // Empty cell
            else if (maze[i][j] == 1)
                printf(" # "); // Wall
            else
                printf(" * "); // Path
        }
        printf("\n");
    }
}

// Function to check if the position is valid
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path in the maze
int findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // If the destination is reached, mark it and return true
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if current position is safe
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move in all four possible directions
        for (int dir = 0; dir < 4; dir++) {
            int newX = x + row[dir];
            int newY = y + col[dir];

            // Recurse to the next cell
            if (findPath(maze, newX, newY, solution)) {
                return 1;
            }
        }

        // If none of the above movements work, backtrack
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// Main function to execute the maze route finder
int main() {
    // Define a maze (0 = path, 1 = wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 1, 1, 0},
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 0},
        {1, 1, 0, 0, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 1, 1, 1, 1, 1, 0}
    };

    // Create a solution matrix initialized to 0
    int solution[N][N] = {0};

    // Display the original maze
    printf("Original Maze:\n");
    displayMaze(maze);

    // Try to find a path from top-left to bottom-right corner of the maze
    if (findPath(maze, 0, 0, solution)) {
        printf("\nPath Found:\n");
        displayMaze(solution);
    } else {
        printf("No path exists in the maze.\n");
    }

    return 0;
}