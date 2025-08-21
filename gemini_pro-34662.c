//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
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
    point* points;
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
        clusters[i].points = malloc(sizeof(point) * MAX_POINTS);
    }

    // Assign each point to its closest cluster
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
        clusters[closest_cluster].points[clusters[closest_cluster].num_points] = points[i];
        clusters[closest_cluster].num_points++;
    }

    // Update the centroids of the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].num_points;
        clusters[i].centroid.y = sum_y / clusters[i].num_points;
    }

    // Repeat the previous two steps until the clusters no longer change
    int num_iterations = 0;
    while (1) {
        int num_changes = 0;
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
            if (closest_cluster != -1 && closest_cluster != i) {
                num_changes++;
                clusters[closest_cluster].points[clusters[closest_cluster].num_points] = points[i];
                clusters[closest_cluster].num_points++;
            }
        }
        if (num_changes == 0) {
            break;
        }
        num_iterations++;
    }

    // Print the final clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}