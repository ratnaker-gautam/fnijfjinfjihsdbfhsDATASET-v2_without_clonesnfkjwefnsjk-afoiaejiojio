//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

bool grid[N][M];
bool visited[N][M];
int bottom = N - 1;

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf(grid[i][j] ? "F" : ".");
            printf(i == bottom && j == M - 1 ? "\n" : " ");
        }
    }
}

bool percolate(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= M) return false;
    if (visited[x][y]) return false;
    if (!grid[x][y]) return false;
    visited[x][y] = true;
    if (x > 0 && percolate(x - 1, y)) return true;
    if (x < bottom && percolate(x + 1, y)) return true;
    if (y > 0 && percolate(x, y - 1)) return true;
    if (y < M - 1 && percolate(x, y + 1)) return true;
    return false;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    bool reached_bottom = false;
    for (int i = 0; i < N && !reached_bottom; i++) {
        for (int j = 0; j < M; j++) {
            if (percolate(i, j) && i == bottom) {
                reached_bottom = true;
                break;
            }
        }
    }

    printf("Percolation result: %s\n", reached_bottom ? "Yes" : "No");
    print_grid();
    return 0;
}