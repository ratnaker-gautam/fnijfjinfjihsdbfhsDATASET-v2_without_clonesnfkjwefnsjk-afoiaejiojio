//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define N 5

int maze[N][N] = {
    { 0, 1, 0, 0, 0 },
    { 0, 1, 0, 1, 0 },
    { 0, 0, 0, 1, 0 },
    { 1, 1, 0, 0, 0 },
    { 0, 0, 1, 1, 0 }
};

int path[N][N] = {0}; // To track the path taken

// Directions for movement in the maze (right, down, left, up)
int moveX[] = { 0, 1, 0, -1 };
int moveY[] = { 1, 0, -1, 0 };

// Function to check if the next move is valid
int isValidMove(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0 && path[x][y] == 0);
}

// DFS algorithm to find the path
int findPath(int x, int y) {
    // If we reach the bottom-right corner
    if (x == N-1 && y == N-1) {
        path[x][y] = 1; // Mark the end of the path
        return 1; // Path is found
    }

    // Check if the current position is valid
    if (isValidMove(x, y)) {
        path[x][y] = 1; // Mark the current position

        // Explore all possible directions
        for (int dir = 0; dir < 4; dir++) {
            int nextX = x + moveX[dir];
            int nextY = y + moveY[dir];

            // Recursively visit the next cell
            if (findPath(nextX, nextY)) {
                return 1; // Return true if path is found
            }
        }

        // Backtrack if no path is found
        path[x][y] = 0; // Unmark the current position
    }
    return 0; // No path found
}

// Function to print the maze
void printMaze() {
    printf("Maze Layout:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf("* ");
            } else if (maze[i][j] == 1) {
                printf("# ");
            } else {
                printf(". "); // Free space
            }
        }
        printf("\n");
    }
}

int main() {
    printf("Starting Maze Route Finder:\n");
    if (findPath(0, 0)) {
        printf("Path Found:\n");
        printMaze();
    } else {
        printf("No Path Found from start to finish.\n");
    }
    return 0;
}