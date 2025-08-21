//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10
#define M 10

char maze[N][M] = {
    { 'S', '1', '1', '0', '0', '0', '1', '1', '1', '1' },
    { '0', '1', '1', '0', '1', '1', '1', '0', '0', '0' },
    { '0', '0', '1', '0', '1', '1', '1', '0', '1', '1' },
    { '1', '1', '0', '0', '0', '0', '1', '0', '0', 'E' },
    { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1' },
    { '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' },
    { '1', '1', '1', '1', '0', '1', '1', '1', '0', '1' },
    { 'S', '0', '0', '1', '0', '0', '1', '0', '0', '1' },
    { '0', '1', '0', '0', '0', '1', '0', '1', '1', '1' },
    { '1', '1', '1', '1', '1', 'E', '1', '1', '1', '1' }
};

int path[N][M] = {0}; // To store the path

void printMaze();
bool findPath(int, int);

int main() {
    printf("The Maze:\n");
    printMaze();
    
    if (findPath(0, 0)) {
        printf("Path found! Here’s the route:\n");
        printMaze();
    } else {
        printf("No path exists!\n");
    }
    
    return 0;
}

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (path[i][j] == 1)
                printf(" * ");  // Indicates the path
            else if (maze[i][j] == 'E')
                printf(" E ");  // Endpoint
            else if (maze[i][j] == 'S')
                printf(" S ");  // Start point
            else
                printf(" %c ", maze[i][j]);  // Maze walls and passages
        }
        printf("\n");
    }
}

bool findPath(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= M) return false; // Out of bounds
    if (maze[x][y] == '1' || path[x][y] == 1) return false; // Hit a wall or already visited
    if (maze[x][y] == 'E') {
        path[x][y] = 1;  // Mark endpoint
        return true;     // Found the end
    }

    // Mark this cell as part of the path
    path[x][y] = 1;

    // Check all four possible directions (up, down, left, right)
    if (findPath(x + 1, y) || findPath(x - 1, y) || 
        findPath(x, y + 1) || findPath(x, y - 1)) {
        return true; // A path has been found
    }

    // Unmark this cell (backtracking)
    path[x][y] = 0;
    return false; // No path found
}