//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Dimension of the grid

// Define the possible moves: right, down, left, up
int row[] = {0, 1, 0, -1};
int col[] = {1, 0, -1, 0};

// A structure to represent a cell in the grid
typedef struct {
    int x;
    int y;
} Cell;

bool isSafe(int grid[N][N], int visited[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 1 && !visited[x][y]);
}

void printPath(Cell path[], int pathIndex) {
    printf("Path found: ");
    for (int i = 0; i < pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool findPathUtil(int grid[N][N], int visited[N][N], int x, int y, Cell path[], int *pathIndex) {
    if (x == N - 1 && y == N - 1) {
        path[*pathIndex].x = x;
        path[*pathIndex].y = y;
        (*pathIndex)++;
        printPath(path, *pathIndex);
        return true;
    }

    if (isSafe(grid, visited, x, y)) {
        visited[x][y] = 1;
        path[*pathIndex].x = x;
        path[*pathIndex].y = y;
        (*pathIndex)++;

        for (int i = 0; i < 4; i++) {
            int nextX = x + row[i];
            int nextY = y + col[i];
            if (findPathUtil(grid, visited, nextX, nextY, path, pathIndex)) {
                return true;
            }
        }

        (*pathIndex)--; // Backtrack
        visited[x][y] = 0; // Mark cell as unvisited
    }
    return false;
}

void findPathInGrid(int grid[N][N]) {
    int visited[N][N];
    memset(visited, 0, sizeof(visited));

    Cell path[N * N]; // Path array to store the path
    int pathIndex = 0;

    if (!findPathUtil(grid, visited, 0, 0, path, &pathIndex)) {
        printf("No path found!\n");
    }
}

int main() {
    int grid[N][N] = {
        {1, 0, 0, 0, 1},
        {1, 1, 0, 1, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {1, 1, 0, 1, 1}
    };

    printf("Grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    findPathInGrid(grid);
    return 0;
}