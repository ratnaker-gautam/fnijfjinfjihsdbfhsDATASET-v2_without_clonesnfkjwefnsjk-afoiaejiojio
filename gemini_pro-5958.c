//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

// Point structure
typedef struct Point {
    double x;
    double y;
} Point;

// Cluster structure
typedef struct Cluster {
    Point centroid;
    int num_points;
    Point *points;
} Cluster;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to assign a point to a cluster
int assign_cluster(Point point, Cluster *clusters, int num_clusters) {
    int closest_cluster = -1;
    double min_distance = INFINITY;

    for (int i = 0; i < num_clusters; i++) {
        double dist = distance(point, clusters[i].centroid);
        if (dist < min_distance) {
            min_distance = dist;
            closest_cluster = i;
        }
    }

    return closest_cluster;
}

// Function to update the centroid of a cluster
void update_centroid(Cluster *cluster) {
    double sum_x = 0;
    double sum_y = 0;

    for (int i = 0; i < cluster->num_points; i++) {
        sum_x += cluster->points[i].x;
        sum_y += cluster->points[i].y;
    }

    cluster->centroid.x = sum_x / cluster->num_points;
    cluster->centroid.y = sum_y / cluster->num_points;
}

// Function to perform k-means clustering
void kmeans(Point *points, int num_points, int num_clusters) {
    // Initialize clusters
    Cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = points[i].x;
        clusters[i].centroid.y = points[i].y;
        clusters[i].num_points = 0;
        clusters[i].points = malloc(sizeof(Point) * MAX_POINTS);
    }

    // Assign points to clusters
    for (int i = 0; i < num_points; i++) {
        int cluster_idx = assign_cluster(points[i], clusters, num_clusters);
        clusters[cluster_idx].points[clusters[cluster_idx].num_points] = points[i];
        clusters[cluster_idx].num_points++;
    }

    // Update cluster centroids
    for (int i = 0; i < num_clusters; i++) {
        update_centroid(&clusters[i]);
    }

    // Repeat until convergence
    int converged = 0;
    while (!converged) {
        converged = 1;

        // Assign points to clusters
        for (int i = 0; i < num_points; i++) {
            int cluster_idx = assign_cluster(points[i], clusters, num_clusters);
            if (cluster_idx != assign_cluster(points[i], clusters, num_clusters)) {
                converged = 0;
            }
            clusters[cluster_idx].points[clusters[cluster_idx].num_points] = points[i];
            clusters[cluster_idx].num_points++;
        }

        // Update cluster centroids
        for (int i = 0; i < num_clusters; i++) {
            update_centroid(&clusters[i]);
        }
    }

    // Print cluster assignments
    for (int i = 0; i < num_points; i++) {
        int cluster_idx = assign_cluster(points[i], clusters, num_clusters);
        printf("Point %d belongs to cluster %d\n", i + 1, cluster_idx + 1);
    }
}

int main() {
    // Initialize points
    Point points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
        {11, 12},
        {13, 14},
        {15, 16},
        {17, 18},
        {19, 20}
    };

    // Perform k-means clustering
    kmeans(points, sizeof(points) / sizeof(points[0]), 3);

    return 0;
}