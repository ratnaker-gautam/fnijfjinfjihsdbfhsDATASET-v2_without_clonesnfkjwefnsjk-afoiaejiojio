//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 100

int grid[N][N];
int visited[N][N];
int cluster_size[N*N];
int num_clusters;

void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
            visited[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int i, int j) {
    return (i >= 0 && i < N && j >= 0 && j < N && !visited[i][j] && grid[i][j] == 1);
}

void dfs(int i, int j) {
    if (!is_valid(i, j)) {
        return;
    }

    visited[i][j] = 1;
    cluster_size[num_clusters]++;

    dfs(i-1, j);
    dfs(i+1, j);
    dfs(i, j-1);
    dfs(i, j+1);
}

void find_clusters() {
    num_clusters = 0;
    memset(cluster_size, 0, sizeof(cluster_size));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (!visited[i][j] && grid[i][j] == 1) {
                dfs(i, j);
                num_clusters++;
            }
        }
    }
}

int main() {
    init_grid();

    printf("Initial grid:\n");
    print_grid();

    find_clusters();

    printf("\nCluster sizes:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("%d ", cluster_size[i]);
    }
    printf("\n");

    return 0;
}