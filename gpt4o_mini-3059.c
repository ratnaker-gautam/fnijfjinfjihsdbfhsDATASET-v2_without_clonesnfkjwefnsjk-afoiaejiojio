//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 5

// Structure to hold a coordinate in the grid
typedef struct {
    int x, y;
} Point;

// Directions for movement: right, down, left, up
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

bool isSafe(int grid[N][N], int x, int y, bool visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0 && !visited[x][y]);
}

void printPath(Point path[], int pathIndex) {
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool findPathUtil(int grid[N][N], int x, int y, Point path[], int pathIndex, bool visited[N][N]) {
    if (x == N-1 && y == N-1) {
        path[pathIndex].x = x;
        path[pathIndex].y = y;
        printPath(path, pathIndex);
        return true;
    }

    visited[x][y] = true;
    path[pathIndex].x = x;
    path[pathIndex].y = y;
    
    for (int dir = 0; dir < 4; dir++) {
        int newX = x + rowDir[dir];
        int newY = y + colDir[dir];
        
        if (isSafe(grid, newX, newY, visited)) {
            if (findPathUtil(grid, newX, newY, path, pathIndex + 1, visited))
                return true;
        }
    }

    visited[x][y] = false; // Backtrack
    return false;
}

void findPath(int grid[N][N]) {
    bool visited[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            visited[i][j] = false;

    Point path[N*N]; // Maximum possible path length
    if (!findPathUtil(grid, 0, 0, path, 0, visited)) {
        printf("Path does not exist\n");
    }
}

int main() {
    int grid[N][N] = {
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0}
    };

    printf("Path from (0,0) to (4,4):\n");
    findPath(grid);
    return 0;
}