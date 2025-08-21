//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point centroid;
    int num_points;
} cluster;

int main() {
    // Generate some random points
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Initialize the clusters
    cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
    }

    // Assign each point to the closest cluster
    for (int i = 0; i < MAX_POINTS; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < MAX_CLUSTERS; j++) {
            double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].num_points++;
    }

    // Update the centroids of the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < MAX_POINTS; j++) {
            if (clusters[i].num_points > 0) {
                clusters[i].centroid.x += points[j].x / clusters[i].num_points;
                clusters[i].centroid.y += points[j].y / clusters[i].num_points;
            }
        }
    }

    // Repeat the previous two steps until the clusters no longer change
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < MAX_POINTS; i++) {
            double min_distance = INFINITY;
            int closest_cluster = -1;
            for (int j = 0; j < MAX_CLUSTERS; j++) {
                double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
                if (distance < min_distance) {
                    min_distance = distance;
                    closest_cluster = j;
                }
            }
            if (closest_cluster != clusters[i].num_points) {
                clusters[clusters[i].num_points].num_points--;
                clusters[closest_cluster].num_points++;
                changed = 1;
            }
        }
        for (int i = 0; i < MAX_CLUSTERS; i++) {
            clusters[i].centroid.x = 0;
            clusters[i].centroid.y = 0;
            for (int j = 0; j < MAX_POINTS; j++) {
                if (clusters[i].num_points > 0) {
                    clusters[i].centroid.x += points[j].x / clusters[i].num_points;
                    clusters[i].centroid.y += points[j].y / clusters[i].num_points;
                }
            }
        }
    }

    // Print the final clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        printf("  Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("  Number of points: %d\n", clusters[i].num_points);
        printf("\n");
    }

    return 0;
}