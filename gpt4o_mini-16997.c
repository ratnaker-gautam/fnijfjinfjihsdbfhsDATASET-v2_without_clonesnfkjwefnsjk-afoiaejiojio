//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

char maze[N][N] = {
    {'S', '0', '1', '0', '0'},
    {'0', '0', '1', '0', '1'},
    {'1', '0', '1', '0', '0'},
    {'0', '0', '0', '1', '0'},
    {'1', '1', '0', '0', 'E'}
};

bool visited[N][N];

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] != '1' && !visited[x][y]);
}

bool findPath(int x, int y) {
    // If we reached the end
    if (maze[x][y] == 'E') {
        visited[x][y] = true;
        return true;
    }

    // Mark this cell as visited
    visited[x][y] = true;

    // Move in all four possible directions
    int row[] = { -1, 1, 0, 0 };
    int col[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        int newX = x + row[i];
        int newY = y + col[i];

        if (isSafe(newX, newY)) {
            if (findPath(newX, newY)) {
                return true;
            }
        }
    }

    // Backtrack
    visited[x][y] = false;
    return false;
}

void initVisited() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = false;
        }
    }
}

int main() {
    printf("Maze:\n");
    printMaze();

    initVisited();

    if (findPath(0, 0)) {
        printf("Path found from 'S' to 'E'.\n");
    } else {
        printf("No path exists from 'S' to 'E'.\n");
    }

    return 0;
}