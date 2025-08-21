//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int grid[N][M];
int visited[N][M];
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int r, int c) {
    return r >= 0 && r < N && c >= 0 && c < M;
}

void percolate(int r, int c) {
    visited[r][c] = 1;
    grid[r][c] = 1;

    for (int i = 0; i < 4; i++) {
        int new_r = r + dr[i];
        int new_c = c + dc[i];

        if (is_valid(new_r, new_c) && grid[new_r][new_c] == 0 && !visited[new_r][new_c]) {
            percolate(new_r, new_c);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
            visited[i][j] = 0;
        }
    }

    int r, c;
    if (scanf("%d%d", &r, &c) != 2) {
        printf("Invalid input. Please enter row and column numbers.\n");
        return 1;
    }

    if (is_valid(r, c) && grid[r][c] == 0) {
        percolate(r, c);
        print_grid();
    } else {
        printf("Invalid input or cell is already visited.\n");
    }

    return 0;
}