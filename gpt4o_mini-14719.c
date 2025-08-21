//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Size of the Maze (N x N)

// Directions: up, down, left, right
const int rowNum[] = {-1, 1, 0, 0};
const int colNum[] = {0, 0, -1, 1};

// Structure to hold coordinates
typedef struct {
    int x;
    int y;
} Coordinate;

// Function to check if a move is within bounds and valid
int isSafe(int maze[N][N], int x, int y, int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N 
            && maze[x][y] == 0 && !visited[x][y]);
}

// Depth-First Search to find a path from start to end
int findPath(int maze[N][N], int visited[N][N], int x, int y, 
              Coordinate *path, int stepCount) {
    // Check if (x, y) is the destination
    if (x == N - 1 && y == N - 1) {
        path[stepCount] = (Coordinate){x, y};
        return 1;  // Path found
    }

    // Mark the current cell as visited
    visited[x][y] = 1;
    path[stepCount] = (Coordinate){x, y};  // Add to path

    // Explore the current cell's neighbors
    for (int i = 0; i < 4; i++) {
        int nextX = x + rowNum[i];
        int nextY = y + colNum[i];

        // If the next cell is safe, recursively explore it
        if (isSafe(maze, nextX, nextY, visited)) {
            if (findPath(maze, visited, nextX, nextY, path, stepCount + 1)) {
                return 1;  // Path found through this neighbor
            }
        }
    }

    // Backtrack: Remove current cell from path
    visited[x][y] = 0;
    return 0;  // No path found from this position
}

// Function to initiate the path finding process
void mazeRouteFinder(int maze[N][N]) {
    int visited[N][N] = {0};  // Tracking visited cells
    Coordinate path[N * N];   // Store the path
    if (findPath(maze, visited, 0, 0, path, 0)) {
        printf("Path to the exit:\n");
        for (int i = 0; i < N * N; i++) {
            if (path[i].x == 0 && path[i].y == 0) break;
            printf("(%d, %d) ", path[i].x, path[i].y);
        }
        printf("\n");
    } else {
        printf("No path found from start to exit.\n");
    }
}

// Main function
int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 0, 0, 0}
    };

    mazeRouteFinder(maze);
    return 0;
}