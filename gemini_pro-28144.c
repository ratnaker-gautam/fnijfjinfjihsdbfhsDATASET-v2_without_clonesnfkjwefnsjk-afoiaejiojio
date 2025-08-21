//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    int size;
    point *points;
} cluster;

void print_point(point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

void print_cluster(cluster c) {
    printf("Cluster size: %d\n", c.size);
    for (int i = 0; i < c.size; i++) {
        print_point(c.points[i]);
    }
    printf("\n");
}

void print_clusters(cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        print_cluster(clusters[i]);
    }
}

int main() {
    // Create a set of points.
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Create a set of clusters.
    cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].size = 0;
        clusters[i].points = malloc(sizeof(point) * MAX_POINTS);
    }

    // Assign each point to a cluster.
    for (int i = 0; i < MAX_POINTS; i++) {
        int cluster_index = rand() % MAX_CLUSTERS;
        clusters[cluster_index].points[clusters[cluster_index].size++] = points[i];
    }

    // Print the clusters.
    print_clusters(clusters, MAX_CLUSTERS);

    return 0;
}