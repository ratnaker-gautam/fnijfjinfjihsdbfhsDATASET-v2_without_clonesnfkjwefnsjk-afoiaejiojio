//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define N 10    // Size of the maze
#define TRUE 1
#define FALSE 0

int maze[N][N] = {
    {1, 0, 0, 0, 1, 0, 0, 1, 1, 1},
    {1, 1, 0, 1, 1, 0, 0, 0, 0, 1},
    {0, 1, 0, 0, 1, 1, 1, 1, 0, 1},
    {0, 1, 0, 1, 0, 0, 0, 1, 0, 1},
    {0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 0, 1},
    {0, 0, 0, 1, 0, 0, 0, 1, 1, 1},
    {1, 0, 1, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1}
};

// Directions: Up, Down, Left, Right
int rowNum[] = {-1, 1, 0, 0};
int colNum[] = {0, 0, -1, 1};

int isSafe(int maze[N][N], int x, int y, int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1 && visited[x][y] == 0);
}

int findPath(int maze[N][N], int x, int y, int visited[N][N], int path[N][N]) {
    // Check if we reached the destination
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1; // Mark the path
        return TRUE;
    }

    if (isSafe(maze, x, y, visited)) {
        // Mark the cell as visited
        visited[x][y] = 1;
        path[x][y] = 1; // Store the path

        // Explore in all four possible directions
        for (int direction = 0; direction < 4; direction++) {
            if (findPath(maze, x + rowNum[direction], y + colNum[direction], visited, path)) {
                return TRUE;
            }
        }

        // Backtrack: unmark the cell
        path[x][y] = 0;
        visited[x][y] = 0;
    }

    return FALSE;
}

void printPath(int path[N][N]) {
    printf("Path to exit:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf("-> ");
            } else {
                printf("   ");
            }
            printf("(%d,%d) ", i, j);
        }
        printf("\n");
    }
}

int main() {
    int visited[N][N] = {0}; // To track visited nodes
    int path[N][N] = {0};    // To store the path

    if (findPath(maze, 0, 0, visited, path)) {
        printPath(path);
    } else {
        printf("No path found!\n");
    }

    return 0;
}