//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 1000

typedef struct point {
    double x;
    double y;
} point;

typedef struct cluster {
    point centroid;
    int num_points;
    point *points;
} cluster;

int main() {
    // Initialize the data points
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() / (double)RAND_MAX;
        points[i].y = rand() / (double)RAND_MAX;
    }

    // Initialize the clusters
    cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = rand() / (double)RAND_MAX;
        clusters[i].centroid.y = rand() / (double)RAND_MAX;
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }

    // Assign the data points to the clusters
    for (int i = 0; i < MAX_POINTS; i++) {
        double min_distance = INFINITY;
        int min_cluster = -1;
        for (int j = 0; j < MAX_CLUSTERS; j++) {
            double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                min_cluster = j;
            }
        }
        clusters[min_cluster].num_points++;
        clusters[min_cluster].points = realloc(clusters[min_cluster].points, clusters[min_cluster].num_points * sizeof(point));
        clusters[min_cluster].points[clusters[min_cluster].num_points - 1] = points[i];
    }

    // Update the cluster centroids
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x / clusters[i].num_points;
            clusters[i].centroid.y += clusters[i].points[j].y / clusters[i].num_points;
        }
    }

    // Print the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Number of points: %d\n", clusters[i].num_points);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("Point %d: (%f, %f)\n", j + 1, clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}