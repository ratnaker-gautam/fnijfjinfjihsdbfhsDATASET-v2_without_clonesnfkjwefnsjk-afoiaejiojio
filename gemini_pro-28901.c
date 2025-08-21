//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point *points;
    int num_points;
} cluster;

int main() {
    // Create a set of points.
    point points[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};
    int num_points = sizeof(points) / sizeof(point);

    // Create a set of clusters.
    cluster clusters[3];
    clusters[0].points = points;
    clusters[0].num_points = num_points;
    clusters[1].points = NULL;
    clusters[1].num_points = 0;
    clusters[2].points = NULL;
    clusters[2].num_points = 0;

    // Assign each point to a cluster.
    for (int i = 0; i < num_points; i++) {
        // Find the closest cluster to the point.
        int closest_cluster = 0;
        double closest_distance = sqrt(pow(points[i].x - clusters[0].points[0].x, 2) + pow(points[i].y - clusters[0].points[0].y, 2));
        for (int j = 1; j < 3; j++) {
            double distance = sqrt(pow(points[i].x - clusters[j].points[0].x, 2) + pow(points[i].y - clusters[j].points[0].y, 2));
            if (distance < closest_distance) {
                closest_cluster = j;
                closest_distance = distance;
            }
        }

        // Assign the point to the closest cluster.
        clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, (clusters[closest_cluster].num_points + 1) * sizeof(point));
        clusters[closest_cluster].points[clusters[closest_cluster].num_points] = points[i];
        clusters[closest_cluster].num_points++;
    }

    // Print the clusters.
    for (int i = 0; i < 3; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%d, %d)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}