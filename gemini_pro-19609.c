//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define P 0.5

typedef struct {
    int x, y;
} point;

int grid[N][N];
int visited[N][N];
int cluster_size;
int largest_cluster;

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void print_visited() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", visited[i][j]);
        }
        printf("\n");
    }
}

void generate_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < P * RAND_MAX) ? 1 : 0;
        }
    }
}

void dfs(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) return;
    if (visited[x][y]) return;
    if (!grid[x][y]) return;

    cluster_size++;
    visited[x][y] = 1;

    dfs(x-1, y);
    dfs(x+1, y);
    dfs(x, y-1);
    dfs(x, y+1);
}

int find_largest_cluster() {
    cluster_size = 0;
    largest_cluster = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (!visited[i][j] && grid[i][j]) {
                cluster_size = 0;
                dfs(i, j);
                if (cluster_size > largest_cluster) {
                    largest_cluster = cluster_size;
                }
            }
        }
    }

    return largest_cluster;
}

int main() {
    srand(time(NULL));

    generate_grid();
    print_grid();

    find_largest_cluster();
    printf("Largest cluster: %d\n", largest_cluster);

    return 0;
}