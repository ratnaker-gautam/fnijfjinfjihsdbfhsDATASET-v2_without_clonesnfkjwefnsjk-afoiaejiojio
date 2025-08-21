//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
/*
 * Percolation Simulator in the style of Alan Turing
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

typedef struct {
    bool open;
    int color;
    int cluster;
} Site;

void init_sites(Site sites[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sites[i][j].open = false;
            sites[i][j].color = 0;
            sites[i][j].cluster = -1;
        }
    }
}

void open_site(Site sites[N][N], int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return;
    }
    sites[x][y].open = true;
}

bool is_open(Site sites[N][N], int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return false;
    }
    return sites[x][y].open;
}

int get_cluster(Site sites[N][N], int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return -1;
    }
    return sites[x][y].cluster;
}

void set_cluster(Site sites[N][N], int x, int y, int cluster) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return;
    }
    sites[x][y].cluster = cluster;
}

void add_to_cluster(Site sites[N][N], int x, int y, int cluster) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return;
    }
    if (sites[x][y].cluster != -1) {
        return;
    }
    sites[x][y].cluster = cluster;
    add_to_cluster(sites, x, y - 1, cluster);
    add_to_cluster(sites, x, y + 1, cluster);
    add_to_cluster(sites, x - 1, y, cluster);
    add_to_cluster(sites, x + 1, y, cluster);
}

bool percolates(Site sites[N][N]) {
    for (int i = 0; i < N; i++) {
        if (get_cluster(sites, i, 0) != -1 && get_cluster(sites, i, N - 1) != -1) {
            return true;
        }
    }
    return false;
}

void print_sites(Site sites[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sites[i][j].open) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Site sites[N][N];

    init_sites(sites);

    for (int i = 0; i < N * N; i++) {
        int x = rand() % N;
        int y = rand() % N;

        open_site(sites, x, y);
    }

    int cluster = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (is_open(sites, i, j) && get_cluster(sites, i, j) == -1) {
                add_to_cluster(sites, i, j, cluster);
                cluster++;
            }
        }
    }

    printf("Percolates: %s\n", percolates(sites) ? "true" : "false");
    print_sites(sites);

    return 0;
}