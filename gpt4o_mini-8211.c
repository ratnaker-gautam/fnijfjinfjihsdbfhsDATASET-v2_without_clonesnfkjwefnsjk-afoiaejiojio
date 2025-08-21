//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Directions for moving in the grid: right, down, left, up
int rowDirections[] = {0, 1, 0, -1};
int colDirections[] = {1, 0, -1, 0};

// Structure to represent each cell in the grid
typedef struct {
    int x, y;
    int prevX, prevY; // To trace the path
} Cell;

int isSafe(int maze[N][N], int visited[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] && !visited[x][y]);
}

void printPath(Cell path[]) {
    for (int i = 0; path[i].x != -1; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

int solveMaze(int maze[N][N], int x, int y, Cell path[], int step, int visited[N][N]) {
    // If destination is reached
    if (x == N - 1 && y == N - 1) {
        path[step].x = x;
        path[step].y = y;
        path[step + 1].x = -1; // Mark the end of the path
        printPath(path);
        return 1; // Path found
    }

    // Mark the cell as visited
    visited[x][y] = 1;
    path[step].x = x;
    path[step].y = y;

    // Explore all four directions
    for (int i = 0; i < 4; i++) {
        int newX = x + rowDirections[i];
        int newY = y + colDirections[i];

        if (isSafe(maze, visited, newX, newY)) {
            // Recur for the next cell
            if (solveMaze(maze, newX, newY, path, step + 1, visited)) {
                return 1; // Path found
            }
        }
    }

    // Backtrack - unmark the cell as part of the path
    visited[x][y] = 0;
    return 0; // Path not found
}

int main() {
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };

    int visited[N][N] = { {0} }; // Array to mark visited cells
    Cell path[N * N]; // Store path
    
    // Initialize path structure
    for (int i = 0; i < N * N; i++) {
        path[i].x = -1;
        path[i].y = -1;
    }

    printf("Path from (0,0) to (4,4):\n");
    if (!solveMaze(maze, 0, 0, path, 0, visited)) {
        printf("No path found!\n");
    }

    return 0;
}