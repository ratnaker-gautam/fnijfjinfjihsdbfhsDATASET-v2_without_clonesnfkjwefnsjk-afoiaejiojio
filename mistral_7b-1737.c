//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 11
#define START_X 1
#define START_Y 1
#define END_X 18
#define END_Y 10

typedef struct {
    int x, y;
} point;

void print_maze_ascii(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    int i, j;
    for (i = 0; i < MAZE_HEIGHT; i++) {
        for (j = 0; j < MAZE_WIDTH; j++) {
            if (i == 0 || i == MAZE_HEIGHT - 1 || j == 0 || j == MAZE_WIDTH - 1)
                printf("%c", i == 0 ? '#' : (j == 0 ? '#' : (maze[i][j] ? '.' : '#')));
            else
                printf("%c", maze[i][j] ? '.' : '#');
        }
        printf("\n");
    }
}

void print_maze_array(int maze[MAZE_HEIGHT][MAZE_WIDTH]) {
    int i, j;
    for (i = 0; i < MAZE_HEIGHT; i++) {
        for (j = 0; j < MAZE_WIDTH; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void dfs(int maze[MAZE_HEIGHT][MAZE_WIDTH], int visited[MAZE_HEIGHT][MAZE_WIDTH], point stack[MAZE_WIDTH * MAZE_HEIGHT], int top, int x, int y) {
    visited[y][x] = 1;
    stack[top++] = (point){x, y};
    maze[y][x] = 0;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && !visited[ny][nx] && maze[ny][nx])
            dfs(maze, visited, stack, top, nx, ny);
    }
}

int main() {
    int maze[MAZE_HEIGHT][MAZE_WIDTH];

    for (int i = 0; i < MAZE_HEIGHT; i++)
        for (int j = 0; j < MAZE_WIDTH; j++)
            maze[i][j] = 1;

    memset(maze[START_Y][MAZE_WIDTH], 0, MAZE_WIDTH);
    memset(maze[END_Y][MAZE_WIDTH], 0, MAZE_WIDTH);
    maze[START_Y][START_X] = maze[END_Y][END_X] = 0;

    int visited[MAZE_HEIGHT][MAZE_WIDTH] = {0};
    point stack[MAZE_WIDTH * MAZE_HEIGHT] = {0};
    int top = 0;

    dfs(maze, visited, stack, top, START_X, START_Y);

    int choice;
    printf("Choose the output style:\n1. ASCII art\n2. Array index format\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            print_maze_ascii(maze);
            break;
        case 2:
            print_maze_array(maze);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }

    return 0;
}