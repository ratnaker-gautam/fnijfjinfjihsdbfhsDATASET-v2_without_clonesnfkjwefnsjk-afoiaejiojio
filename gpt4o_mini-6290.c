//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Size of the maze

int maze[N][N] = {
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 0, 1, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1, 0, 1, 1, 1},
    {0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 1, 1, 0},
    {0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 1, 0, 0, 1, 0, 1},
    {0, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 3}  // 3 is the exit point
};

int visited[N][N];

typedef struct {
    int x;
    int y;
} Position;

int isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != 0 && !visited[x][y]);
}

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (visited[i][j]) {
                printf(". ");
            } else if (maze[i][j] == 1) {
                printf("  ");
            } else if (maze[i][j] == 0) {
                printf("X ");
            } else if (maze[i][j] == 3) {
                printf("E ");  // E for exit
            }
        }
        printf("\n");
    }
    printf("\n");
}

int findRoute(Position pos) {
    if (maze[pos.x][pos.y] == 3) {
        visited[pos.x][pos.y] = 1;  // Mark exit as visited
        return 1;  // Found the exit
    }

    // Mark the current position as visited
    visited[pos.x][pos.y] = 1;

    // Directions: down, right, up, left
    int row[] = {1, 0, -1, 0};
    int col[] = {0, 1, 0, -1};

    // Explore all possible directions
    for (int i = 0; i < 4; i++) {
        int newX = pos.x + row[i];
        int newY = pos.y + col[i];
        if (isSafe(newX, newY)) {
            if (findRoute((Position){newX, newY})) {
                return 1;  // Route found
            }
        }
    }

    // Unmark the current position (backtracking)
    visited[pos.x][pos.y] = 0;
    return 0;  // No route found from this position
}

int main() {
    Position start = {0, 0};  // Starting point
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = 0;  // Initialize visited
        }
    }

    printf("Original Maze:\n");
    printMaze();

    if (findRoute(start)) {
        printf("Route found:\n");
        printMaze();
    } else {
        printf("No route found!\n");
    }

    return 0;
}