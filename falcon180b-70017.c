//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int maze[N][N];
int start, end;
int path[N][N];

void init_maze() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    start = 0;
    end = N - 1;
    path[start][end] = 1;
}

void print_maze() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

void print_path() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int i, j;
    path[x][y] = 1;
    if (x == end) {
        print_maze();
        print_path();
        exit(0);
    }
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < N && ny >= 0 && ny < N && maze[nx][ny] == 0 && path[nx][ny] == 0) {
                dfs(nx, ny);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_maze();
    dfs(start, end);
    return 0;
}