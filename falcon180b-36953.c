//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 10
#define N 10

void create_maze(int maze[M][N]) {
    int i, j;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            maze[i][j] = 1;
        }
    }
    int x = rand() % M;
    int y = rand() % N;
    maze[x][y] = 0;
    int count = 0;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    while (count < M * N / 2) {
        int dir = rand() % 4;
        int nx = x + directions[dir][0];
        int ny = y + directions[dir][1];
        if (nx >= 0 && nx < M && ny >= 0 && ny < N && maze[nx][ny] == 1) {
            maze[nx][ny] = 0;
            maze[x][y] |= (1 << dir);
            x = nx;
            y = ny;
            count++;
        }
    }
}

void print_maze(int maze[M][N]) {
    int i, j;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int maze[M][N];
    create_maze(maze);
    print_maze(maze);
    return 0;
}