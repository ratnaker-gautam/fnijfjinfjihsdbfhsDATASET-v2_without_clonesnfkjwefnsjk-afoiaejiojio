//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int maze[N][M] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 0, 0, 0, 0, 1, 1, 0},
    {0, 1, 1, 1, 0, 0, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

void printMaze(int maze[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void solveMaze(int maze[N][M], int x, int y) {
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int nx, ny;
    maze[x][y] = 2;

    for (int i = 0; i < 4; i++) {
        nx = x + dir[i][0];
        ny = y + dir[i][1];
        if (nx >= 0 && nx < N && ny >= 0 && ny < M && maze[nx][ny] == 1) {
            solveMaze(maze, nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    int startX, startY;
    do {
        startX = rand() % N;
        startY = rand() % M;
    } while (maze[startX][startY]!= 1);

    solveMaze(maze, startX, startY);

    printMaze(maze);

    return 0;
}