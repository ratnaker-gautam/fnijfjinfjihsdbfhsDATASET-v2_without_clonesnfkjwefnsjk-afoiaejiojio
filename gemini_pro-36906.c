//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Data point struct
typedef struct {
    double x;
    double y;
} Point;

// Cluster struct
typedef struct {
    Point centroid;  // Centroid of the cluster
    int num_points;  // Number of points in the cluster
} Cluster;

// Function to initialize a cluster
void init_cluster(Cluster *cluster, Point centroid) {
    cluster->centroid = centroid;
    cluster->num_points = 0;
}

// Function to assign a point to a cluster
void assign_point_to_cluster(Cluster *cluster, Point point) {
    cluster->centroid.x += point.x;
    cluster->centroid.y += point.y;
    cluster->num_points++;
}

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to find the closest cluster to a point
Cluster *find_closest_cluster(Cluster *clusters, int num_clusters, Point point) {
    double min_distance = INFINITY;
    Cluster *closest_cluster = NULL;

    for (int i = 0; i < num_clusters; i++) {
        double distance_to_cluster = distance(point, clusters[i].centroid);
        if (distance_to_cluster < min_distance) {
            min_distance = distance_to_cluster;
            closest_cluster = &clusters[i];
        }
    }

    return closest_cluster;
}

// Function to update the centroids of the clusters
void update_centroids(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x /= clusters[i].num_points;
        clusters[i].centroid.y /= clusters[i].num_points;
    }
}

// Main function
int main() {
    // Initialize the points
    Point points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
    };
    int num_points = sizeof(points) / sizeof(points[0]);

    // Initialize the clusters
    Cluster clusters[2];
    init_cluster(&clusters[0], (Point){0, 0});
    init_cluster(&clusters[1], (Point){0, 0});

    // Assign the points to the clusters
    for (int i = 0; i < num_points; i++) {
        Cluster *closest_cluster = find_closest_cluster(clusters, 2, points[i]);
        assign_point_to_cluster(closest_cluster, points[i]);
    }

    // Update the centroids of the clusters
    update_centroids(clusters, 2);

    // Print the clusters
    for (int i = 0; i < 2; i++) {
        printf("Cluster %d: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
    }

    return 0;
}