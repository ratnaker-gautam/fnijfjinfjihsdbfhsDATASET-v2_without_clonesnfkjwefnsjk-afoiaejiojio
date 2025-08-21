//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Directions for moving up, down, left, right
int rowDirections[] = { -1, 1, 0, 0 };
int colDirections[] = { 0, 0, -1, 1 };

// Struct to represent a cell in the maze
typedef struct {
    int x, y;
} Cell;

// Function to print the maze
void printMaze(int maze[N][N], Cell path[], int count) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int isPath = 0;
            for (int k = 0; k < count; k++) {
                if (path[k].x == i && path[k].y == j) {
                    isPath = 1;
                    break;
                }
            }
            if (isPath) {
                printf(" * "); // Mark the path with *
            } else if (maze[i][j] == 1) {
                printf(" # "); // Wall
            } else {
                printf(" . "); // Open space
            }
        }
        printf("\n");
    }
}

// Function to find a path in the maze
int findPath(int maze[N][N], int x, int y, Cell path[], int step) {
    // Check if (x, y) is outside the maze boundaries
    if (x < 0 || x >= N || y < 0 || y >= N) return 0;
    // Check if the cell is a wall or already visited
    if (maze[x][y] == 1) return 0;
    
    // If we have reached the destination
    if (x == N - 1 && y == N - 1) {
        path[step].x = x;
        path[step].y = y;
        return 1;
    }

    // Mark the cell as visited
    maze[x][y] = 1; // Mark as a wall (visited)

    // Store the current position in path
    path[step].x = x;
    path[step].y = y;

    // Explore neighbors
    for (int dir = 0; dir < 4; dir++) {
        if (findPath(maze, x + rowDirections[dir], y + colDirections[dir], path, step + 1)) {
            return 1;
        }
    }

    // Backtrack
    maze[x][y] = 0; // Unmark the cell
    return 0;
}

int main() {
    // Example maze (0 - open cell, 1 - wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    Cell path[N * N]; // Maximum possible steps
    if (findPath(maze, 0, 0, path, 0)) {
        printf("Path found:\n");
        printMaze(maze, path, N * N);
    } else {
        printf("No path found!\n");
    }

    return 0;
}