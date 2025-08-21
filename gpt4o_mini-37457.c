//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

char maze[N][M] = {
    {'0', '0', '1', '0', '0'},
    {'1', '0', '1', '1', '0'},
    {'0', '0', '0', '1', '0'},
    {'0', '1', '0', '0', '0'},
    {'0', '0', '1', '1', '0'}
};

int visited[N][M] = {0};

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (visited[i][j]) {
                printf("\033[1;32m%d \033[0m", visited[i][j]);
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == '0' && !visited[x][y]);
}

int findPath(int x, int y, int step) {
    if (x == N - 1 && y == M - 1) {
        visited[x][y] = step;
        return 1;
    }

    if (isValid(x, y)) {
        visited[x][y] = step;

        if (findPath(x + 1, y, step + 1)) return 1; // Down
        if (findPath(x, y + 1, step + 1)) return 1; // Right
        if (findPath(x - 1, y, step + 1)) return 1; // Up
        if (findPath(x, y - 1, step + 1)) return 1; // Left

        // Backtrack
        visited[x][y] = 0;
    }
    
    return 0;
}

int main() {
    printf("Maze:\n");
    printMaze();

    if (findPath(0, 0, 1)) {
        printf("\nPath found:\n");
        printMaze();
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}