//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int x, y;
} Point;

bool isValidMove(int maze[ROWS][COLS], int x, int y) {
    return (x >= 0 && x < ROWS && y >= 0 && y < COLS && maze[x][y] != -1);
}

void printMaze(int maze[ROWS][COLS], Point start, Point end) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (i == start.x && j == start.y)
                printf("S ");
            else if (i == end.x && j == end.y)
                printf("E ");
            else
                printf("%c ", maze[i][j] == -1 ? '#' : ' ');
        }
        printf("\n");
    }
}

void dfs(int maze[ROWS][COLS], int visited[ROWS][COLS], Point current, Point start, Point end, int *minSteps) {
    visited[current.x][current.y] = 1;

    if (maze[current.x][current.y] == end.x && maze[current.x][current.y] == end.y) {
        *minSteps = current.x + current.y;
        return;
    }

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nextX = current.x + dx[i];
        int nextY = current.y + dy[i];

        if (isValidMove(maze, nextX, nextY)) {
            Point next = {nextX, nextY};
            dfs(maze, visited, next, start, end, minSteps);
        }
    }

    visited[current.x][current.y] = 0;
}

int main() {
    int maze[ROWS][COLS];
    Point start, end;
    int visited[ROWS][COLS] = {0};
    int minSteps = INT_MAX;

    srand(time(NULL));

    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            maze[i][j] = rand() % 2;

    printf("Enter the starting point (x y): ");
    scanf("%d%d", &start.x, &start.y);

    printf("Enter the ending point (x y): ");
    scanf("%d%d", &end.x, &end.y);

    dfs(maze, visited, start, start, end, &minSteps);

    printf("Minimum steps to reach the end: %d\n", minSteps);

    printMaze(maze, start, end);

    return 0;
}