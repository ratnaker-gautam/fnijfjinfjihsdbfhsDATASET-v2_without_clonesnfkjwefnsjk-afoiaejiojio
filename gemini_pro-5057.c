//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define N 100

typedef struct {
    int x, y;
} point;

int grid[N][N];
int visited[N][N];

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void visit(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N || visited[x][y] || grid[x][y] == 0) {
        return;
    }
    visited[x][y] = 1;
    visit(x - 1, y);
    visit(x + 1, y);
    visit(x, y - 1);
    visit(x, y + 1);
}

int main() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                visit(i, j);
            }
        }
    }

    print_grid();

    return 0;
}