//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100
#define M 100
#define WALL '#'
#define SPACE ' '

void print_maze(char maze[N][M]);
void print_path(char maze[N][M], char path[N][M]);
void fill_maze(char maze[N][M]);
void find_path(char maze[N][M], char path[N][M]);

int main() {
    char maze[N][M];
    char path[N][M];

    fill_maze(maze);
    print_maze(maze);

    find_path(maze, path);
    print_path(maze, path);

    return 0;
}

void print_maze(char maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void print_path(char maze[N][M], char path[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (path[i][j] == SPACE) {
                printf("%c", path[i][j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void fill_maze(char maze[N][M]) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (rand() % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = SPACE;
            }
        }
    }
}

void find_path(char maze[N][M], char path[N][M]) {
    int start_x = 0;
    int start_y = 0;
    int end_x = N - 1;
    int end_y = M - 1;

    char stack[N * M];
    int stack_top = 0;

    stack[stack_top++] = start_x * M + start_y;

    while (stack_top > 0) {
        int pos = stack[--stack_top];
        int x = pos / M;
        int y = pos % M;

        if (x == end_x && y == end_y) {
            break;
        }

        if (x > 0 && maze[x - 1][y] == SPACE) {
            stack[stack_top++] = (x - 1) * M + y;
            path[x - 1][y] = SPACE;
        }
        if (x < N - 1 && maze[x + 1][y] == SPACE) {
            stack[stack_top++] = (x + 1) * M + y;
            path[x + 1][y] = SPACE;
        }
        if (y > 0 && maze[x][y - 1] == SPACE) {
            stack[stack_top++] = x * M + y - 1;
            path[x][y - 1] = SPACE;
        }
        if (y < M - 1 && maze[x][y + 1] == SPACE) {
            stack[stack_top++] = x * M + y + 1;
            path[x][y + 1] = SPACE;
        }
    }
}