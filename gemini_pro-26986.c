//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct point {
    double x;
    double y;
} point;

typedef struct cluster {
    point centroid;
    int num_points;
    point* points;
} cluster;

double distance(point a, point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(point* points, int num_points, cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance_to_centroid = distance(points[i], clusters[j].centroid);
            if (distance_to_centroid < min_distance) {
                min_distance = distance_to_centroid;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

void update_centroids(cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].num_points;
        clusters[i].centroid.y = sum_y / clusters[i].num_points;
    }
}

int main() {
    // Generate some random points
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }

    // Initialize the clusters
    cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].centroid.x = rand() % 1000;
        clusters[i].centroid.y = rand() % 1000;
        clusters[i].num_points = 0;
        clusters[i].points = malloc(sizeof(point) * MAX_POINTS);
    }

    // Assign points to clusters
    assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);

    // Update the centroids
    update_centroids(clusters, MAX_CLUSTERS);

    // Repeat the previous two steps until the centroids no longer change
    int num_iterations = 0;
    while (1) {
        int changed = 0;
        for (int i = 0; i < MAX_CLUSTERS; i++) {
            point old_centroid = clusters[i].centroid;
            assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);
            update_centroids(clusters, MAX_CLUSTERS);
            if (distance(old_centroid, clusters[i].centroid) > 0.1) {
                changed = 1;
            }
        }
        if (!changed) {
            break;
        }
        num_iterations++;
    }

    // Print the final clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}