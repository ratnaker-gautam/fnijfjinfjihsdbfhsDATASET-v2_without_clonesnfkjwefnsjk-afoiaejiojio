//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define P_OPEN 0.5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point *points;
    int num_points;
} Cluster;

int grid[GRID_SIZE][GRID_SIZE];
Cluster clusters[GRID_SIZE * GRID_SIZE];
int num_clusters;

// Initialize the grid with random values
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < RAND_MAX * P_OPEN);
        }
    }
}

// Find the cluster that contains the given point
Cluster *find_cluster(Point point) {
    for (int i = 0; i < num_clusters; i++) {
        for (int j = 0; j < clusters[i].num_points; j++) {
            if (clusters[i].points[j].x == point.x && clusters[i].points[j].y == point.y) {
                return &clusters[i];
            }
        }
    }

    return NULL;
}

// Merge two clusters
void merge_clusters(Cluster *cluster1, Cluster *cluster2) {
    for (int i = 0; i < cluster2->num_points; i++) {
        cluster1->points = realloc(cluster1->points, sizeof(Point) * (cluster1->num_points + 1));
        cluster1->points[cluster1->num_points++] = cluster2->points[i];
    }

    free(cluster2->points);
    clusters[num_clusters--] = *cluster1;
}

// Perform the percolation simulation
void simulate_percolation() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j]) {
                // Check if the point is already in a cluster
                Cluster *cluster = find_cluster((Point){i, j});

                // If the point is not in a cluster, create a new cluster
                if (!cluster) {
                    cluster = &clusters[num_clusters++];
                    cluster->points = malloc(sizeof(Point));
                    cluster->num_points = 0;
                }

                // Add the point to the cluster
                cluster->points = realloc(cluster->points, sizeof(Point) * (cluster->num_points + 1));
                cluster->points[cluster->num_points++] = (Point){i, j};

                // Check if the cluster percolates
                if (cluster->num_points >= GRID_SIZE) {
                    printf("Percolation occurred!\n");
                    return;
                }

                // Merge with adjacent clusters
                if (i > 0 && grid[i - 1][j]) {
                    Cluster *adjacent_cluster = find_cluster((Point){i - 1, j});
                    if (adjacent_cluster && adjacent_cluster != cluster) {
                        merge_clusters(cluster, adjacent_cluster);
                    }
                }

                if (i < GRID_SIZE - 1 && grid[i + 1][j]) {
                    Cluster *adjacent_cluster = find_cluster((Point){i + 1, j});
                    if (adjacent_cluster && adjacent_cluster != cluster) {
                        merge_clusters(cluster, adjacent_cluster);
                    }
                }

                if (j > 0 && grid[i][j - 1]) {
                    Cluster *adjacent_cluster = find_cluster((Point){i, j - 1});
                    if (adjacent_cluster && adjacent_cluster != cluster) {
                        merge_clusters(cluster, adjacent_cluster);
                    }
                }

                if (j < GRID_SIZE - 1 && grid[i][j + 1]) {
                    Cluster *adjacent_cluster = find_cluster((Point){i, j + 1});
                    if (adjacent_cluster && adjacent_cluster != cluster) {
                        merge_clusters(cluster, adjacent_cluster);
                    }
                }
            }
        }
    }

    printf("Percolation did not occur.\n");
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    srand(time(NULL));

    init_grid();
    print_grid();
    simulate_percolation();

    return 0;
}