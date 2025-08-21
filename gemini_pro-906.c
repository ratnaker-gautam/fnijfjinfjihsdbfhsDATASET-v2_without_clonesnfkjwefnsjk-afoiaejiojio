//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t centroid;
    int num_points;
    point_t *points;
} cluster_t;

double distance(point_t p1, point_t p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void assign_points_to_clusters(point_t *points, int num_points, cluster_t *clusters, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_distance) {
                min_distance = dist;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

void update_centroids(cluster_t *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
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
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
        clusters[i].points = malloc(sizeof(point_t) * MAX_POINTS);
    }

    // Assign the points to the clusters
    assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);

    // Update the centroids
    update_centroids(clusters, MAX_CLUSTERS);

    // Repeat the previous two steps until the centroids no longer change
    int num_iterations = 0;
    while (1) {
        assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);
        update_centroids(clusters, MAX_CLUSTERS);
        if (num_iterations++ > 100) {
            break;
        }
    }

    // Print the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}