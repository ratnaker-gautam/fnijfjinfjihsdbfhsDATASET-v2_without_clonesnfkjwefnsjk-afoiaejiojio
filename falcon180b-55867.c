//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10
#define MAX_PATH 100

int maze[N][M];
int path[MAX_PATH];

void init_maze() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (maze[i][j] == 0) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int i, j, k;
    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};
    int nx, ny;

    path[0] = x;
    path[1] = y;
    for (k = 2; k < MAX_PATH; k++) {
        nx = path[k - 1] + dx[k % 4];
        ny = path[k - 1] + dy[k % 4];

        if (nx >= 0 && nx < N && ny >= 0 && ny < M && maze[nx][ny] == 0) {
            path[k] = nx * M + ny;
        } else {
            break;
        }
    }

    for (i = 0; i < k; i++) {
        nx = path[i] / M;
        ny = path[i] % M;

        if (maze[nx][ny] == 1) {
            maze[nx][ny] = 0;
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_maze();
    print_maze();

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (maze[i][j] == 1) {
                dfs(i, j);
            }
        }
    }

    print_maze();

    return 0;
}