//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>

#define MAZE_ROWS 10
#define MAZE_COLS 10
#define START_X 0
#define START_Y 0

typedef struct {
    int x, y;
} point;

bool maze[MAZE_ROWS][MAZE_COLS];
bool visited[MAZE_ROWS][MAZE_COLS];
point stack[MAZE_ROWS * MAZE_COLS];
int top = 0;

void dfs(int x, int y) {
    visited[x][y] = true;
    maze[x][y] = false;
    point current = {x, y};
    stack[top++] = current;

    int dx[4] = {1, 1, -1, -1};
    int dy[4] = {1, -1, 1, -1};

    for (int i = 0; i < 4; i++) {
        int next_x = x + dx[i], next_y = y + dy[i];

        if (next_x >= 0 && next_x < MAZE_ROWS && next_y >= 0 && next_y < MAZE_COLS &&
            !visited[next_x][next_y] && maze[next_x][next_y]) {
            dfs(next_x, next_y);
        }
    }
}

int main() {
    memset(maze, true, sizeof(maze));
    memset(visited, false, sizeof(visited));

    maze[START_X][START_Y] = false;
    dfs(START_X, START_Y);

    printf("Maze Solved!\n");
    printf("Visited cells:\n");

    for (int i = 0; i < MAZE_ROWS; i++) {
        for (int j = 0; j < MAZE_COLS; j++) {
            if (visited[i][j])
                printf(" X ");
            else
                printf(maze[i][j] ? "## " : "  . ");
        }
        printf("\n");
    }

    return 0;
}