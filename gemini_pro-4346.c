//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point centroid;
    int num_points;
} cluster;

int main() {
    // Create a set of points.
    point points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
        {11, 12},
        {13, 14},
        {15, 16}
    };
    int num_points = sizeof(points) / sizeof(point);

    // Create a set of clusters.
    cluster clusters[] = {
        {{0, 0}, 0},
        {{0, 0}, 0},
        {{0, 0}, 0}
    };
    int num_clusters = sizeof(clusters) / sizeof(cluster);

    // Assign each point to a cluster.
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int min_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                min_cluster = j;
            }
        }
        clusters[min_cluster].num_points++;
        clusters[min_cluster].centroid.x += (points[i].x - clusters[min_cluster].centroid.x) / clusters[min_cluster].num_points;
        clusters[min_cluster].centroid.y += (points[i].y - clusters[min_cluster].centroid.y) / clusters[min_cluster].num_points;
    }

    // Print the clusters.
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Number of points: %d\n", clusters[i].num_points);
        printf("\n");
    }

    return 0;
}