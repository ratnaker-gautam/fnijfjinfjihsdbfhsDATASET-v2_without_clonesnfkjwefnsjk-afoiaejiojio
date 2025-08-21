//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

int visited[MAZE_HEIGHT][MAZE_WIDTH];

int find_path(int x, int y) {
    if (x < 0 || x >= MAZE_WIDTH || y < 0 || y >= MAZE_HEIGHT) {
        return 0;
    }
    if (maze[y][x] == 1) {
        return 0;
    }
    if (visited[y][x] == 1) {
        return 0;
    }

    visited[y][x] = 1;

    if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
        return 1;
    }

    if (find_path(x + 1, y)) {
        return 1;
    }
    if (find_path(x, y + 1)) {
        return 1;
    }
    if (find_path(x - 1, y)) {
        return 1;
    }
    if (find_path(x, y - 1)) {
        return 1;
    }

    visited[y][x] = 0;

    return 0;
}

int main() {
    if (find_path(0, 0)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}