//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t center;
    int num_points;
    point_t *points;
} cluster_t;

double dist(point_t p1, point_t p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int main() {
    // Generate some random points
    point_t points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Initialize the clusters
    cluster_t clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].center.x = rand() % 100;
        clusters[i].center.y = rand() % 100;
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }

    // Assign each point to the closest cluster
    for (int i = 0; i < MAX_POINTS; i++) {
        double min_dist = INFINITY;
        int min_cluster = -1;
        for (int j = 0; j < MAX_CLUSTERS; j++) {
            double dist_to_cluster = dist(points[i], clusters[j].center);
            if (dist_to_cluster < min_dist) {
                min_dist = dist_to_cluster;
                min_cluster = j;
            }
        }
        clusters[min_cluster].num_points++;
        clusters[min_cluster].points = realloc(clusters[min_cluster].points, clusters[min_cluster].num_points * sizeof(point_t));
        clusters[min_cluster].points[clusters[min_cluster].num_points - 1] = points[i];
    }

    // Update the cluster centers
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].center.x = sum_x / clusters[i].num_points;
        clusters[i].center.y = sum_y / clusters[i].num_points;
    }

    // Repeat the previous two steps until the clusters no longer change
    int num_iterations = 0;
    while (1) {
        int changed = 0;
        for (int i = 0; i < MAX_POINTS; i++) {
            double min_dist = INFINITY;
            int min_cluster = -1;
            for (int j = 0; j < MAX_CLUSTERS; j++) {
                double dist_to_cluster = dist(points[i], clusters[j].center);
                if (dist_to_cluster < min_dist) {
                    min_dist = dist_to_cluster;
                    min_cluster = j;
                }
            }
            if (min_cluster != min_cluster) {
                changed = 1;
                clusters[min_cluster].num_points--;
                clusters[min_cluster].points = realloc(clusters[min_cluster].points, clusters[min_cluster].num_points * sizeof(point_t));
                clusters[min_cluster].points[clusters[min_cluster].num_points - 1] = points[i];
            }
        }
        for (int i = 0; i < MAX_CLUSTERS; i++) {
            double sum_x = 0;
            double sum_y = 0;
            for (int j = 0; j < clusters[i].num_points; j++) {
                sum_x += clusters[i].points[j].x;
                sum_y += clusters[i].points[j].y;
            }
            clusters[i].center.x = sum_x / clusters[i].num_points;
            clusters[i].center.y = sum_y / clusters[i].num_points;
        }
        num_iterations++;
        if (!changed) {
            break;
        }
    }

    // Print the final clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        printf("Center: (%f, %f)\n", clusters[i].center.x, clusters[i].center.y);
        printf("Number of points: %d\n", clusters[i].num_points);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("Point %d: (%f, %f)\n", j, clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}