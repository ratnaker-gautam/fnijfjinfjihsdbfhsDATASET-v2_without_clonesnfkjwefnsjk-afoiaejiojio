//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>

#define GRID_SIZE 100
#define P_OPEN 0.5

typedef struct {
    bool open;
    int cluster_id;
} site_t;

site_t grid[GRID_SIZE][GRID_SIZE];

int num_open_sites = 0;
int num_clusters = 0;
int cluster_sizes[GRID_SIZE * GRID_SIZE];

void open_site(int i, int j) {
    if (!grid[i][j].open) {
        grid[i][j].open = true;
        num_open_sites++;
        cluster_sizes[num_clusters]++;
    }
}

int get_cluster_id(int i, int j) {
    int up_id = (i > 0) ? grid[i - 1][j].cluster_id : -1;
    int left_id = (j > 0) ? grid[i][j - 1].cluster_id : -1;
    int max_id = up_id > left_id ? up_id : left_id;
    if (max_id == -1) {
        grid[i][j].cluster_id = num_clusters;
        cluster_sizes[num_clusters] = 1;
        num_clusters++;
        return num_clusters - 1;
    } else {
        if (up_id != -1 && up_id != max_id) {
            cluster_sizes[max_id] += cluster_sizes[up_id];
            cluster_sizes[up_id] = 0;
            for (int k = 0; k < GRID_SIZE; k++) {
                for (int l = 0; l < GRID_SIZE; l++) {
                    if (grid[k][l].cluster_id == up_id) {
                        grid[k][l].cluster_id = max_id;
                    }
                }
            }
        }
        if (left_id != -1 && left_id != max_id) {
            cluster_sizes[max_id] += cluster_sizes[left_id];
            cluster_sizes[left_id] = 0;
            for (int k = 0; k < GRID_SIZE; k++) {
                for (int l = 0; l < GRID_SIZE; l++) {
                    if (grid[k][l].cluster_id == left_id) {
                        grid[k][l].cluster_id = max_id;
                    }
                }
            }
        }
        return max_id;
    }
}

bool is_percolating() {
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0].cluster_id != -1 && grid[i][GRID_SIZE - 1].cluster_id != -1 && grid[i][0].cluster_id == grid[i][GRID_SIZE - 1].cluster_id) {
            return true;
        }
    }
    return false;
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j].open);
        }
        printf("\n");
    }
}

void print_cluster_sizes() {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: %d sites\n", i, cluster_sizes[i]);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].open = false;
            grid[i][j].cluster_id = -1;
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() < (P_OPEN * RAND_MAX)) {
                open_site(i, j);
            }
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].open) {
                get_cluster_id(i, j);
            }
        }
    }

    print_grid();
    printf("\n");
    print_cluster_sizes();
    printf("\n");
    printf("Number of open sites: %d\n", num_open_sites);
    printf("Number of clusters: %d\n", num_clusters);
    printf("Percolating: %s\n", is_percolating() ? "true" : "false");

    return 0;
}