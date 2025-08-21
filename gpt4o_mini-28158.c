//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdbool.h>

#define N 5   // Size of the maze

// Function to display the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" ");
            else if (maze[i][j] == -1)
                printf(". ");
            else
                printf("# ");
        }
        printf("\n");
    }
}

// Function to check if (x, y) is a valid move
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to find the path using DFS
bool findPath(int maze[N][N], int x, int y) {
    // Destination is reached
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = -1; // Mark the destination in the output
        return true;
    }

    // Check if the current position is safe
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        maze[x][y] = -1;

        // Move in the direction of the path
        // Move to the right
        if (findPath(maze, x, y + 1))
            return true;

        // Move down
        if (findPath(maze, x + 1, y))
            return true;

        // Move to the left
        if (findPath(maze, x, y - 1))
            return true;

        // Move up
        if (findPath(maze, x - 1, y))
            return true;

        // Backtrack: unmark the cell
        maze[x][y] = 1; 
    }
    return false;
}

// Driver function
int main() {
    // A sample maze, 1s are pathways, 0s are walls
    int maze[N][N] = {
        {1, 0, 0, 1, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {1, 0, 1, 0, 1}
    };

    printf("Original Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0)) {
        printf("\nPath found:\n");
        printMaze(maze);
    } else {
        printf("\nNo path found\n");
    }

    return 0;
}