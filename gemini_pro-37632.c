//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point centroid;
    int num_points;
    point *points;
} cluster;

int main() {
    // Generate some random points
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = (double)rand() / RAND_MAX;
        points[i].y = (double)rand() / RAND_MAX;
    }

    // Initialize the clusters
    cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = (double)rand() / RAND_MAX;
        clusters[i].centroid.y = (double)rand() / RAND_MAX;
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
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
        clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(point));
        clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = points[i];
    }

    // Update the centroids of the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x;
            clusters[i].centroid.y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x /= clusters[i].num_points;
        clusters[i].centroid.y /= clusters[i].num_points;
    }

    // Repeat the previous two steps until the centroids no longer change
    int converged = 0;
    while (!converged) {
        converged = 1;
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
                converged = 0;
                clusters[clusters[i].num_points].num_points--;
                clusters[closest_cluster].num_points++;
                clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(point));
                clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = points[i];
            }
        }
        for (int i = 0; i < MAX_CLUSTERS; i++) {
            clusters[i].centroid.x = 0;
            clusters[i].centroid.y = 0;
            for (int j = 0; j < clusters[i].num_points; j++) {
                clusters[i].centroid.x += clusters[i].points[j].x;
                clusters[i].centroid.y += clusters[i].points[j].y;
            }
            clusters[i].centroid.x /= clusters[i].num_points;
            clusters[i].centroid.y /= clusters[i].num_points;
        }
    }

    // Print the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}