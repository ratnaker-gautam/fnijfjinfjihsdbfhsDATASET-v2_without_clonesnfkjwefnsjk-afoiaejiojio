//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 6
#define M 6
#define WHITE 0
#define GRAY 1
#define BLACK 2

int graph[N][M];
int color[N][M];
int sx, sy, ex, ey;

void init() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            graph[i][j] = rand() % 3;
            color[i][j] = WHITE;
        }
    }
    sx = rand() % N;
    sy = rand() % M;
    ex = rand() % N;
    ey = rand() % M;
    graph[sx][sy] = 0;
    graph[ex][ey] = 0;
}

void print_graph() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void print_color() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", color[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < N && ny >= 0 && ny < M && graph[nx][ny]!= 0)
                count++;
        }
    }
    return count;
}

int dfs(int x, int y) {
    color[x][y] = GRAY;
    int neighbors = count_neighbors(x, y);
    if (neighbors == 0) {
        color[x][y] = BLACK;
        return 1;
    }
    for (int i = 0; i < neighbors; i++) {
        int nx, ny;
        if (graph[x][y] == 1) {
            nx = x + 1;
            ny = y;
        } else {
            nx = x - 1;
            ny = y;
        }
        if (dfs(nx, ny)) {
            color[x][y] = BLACK;
            return 1;
        }
    }
    color[x][y] = WHITE;
    return 0;
}

int main() {
    srand(time(NULL));
    init();
    printf("Graph:\n");
    print_graph();
    printf("Color:\n");
    print_color();
    dfs(sx, sy);
    printf("Color:\n");
    print_color();
    return 0;
}