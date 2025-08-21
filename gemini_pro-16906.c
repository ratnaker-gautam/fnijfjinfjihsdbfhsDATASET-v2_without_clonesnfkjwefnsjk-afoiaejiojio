//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Data point structure
typedef struct {
    double x;
    double y;
} Point;

// Cluster structure
typedef struct {
    Point centroid;
    int num_points;
    Point *points;
} Cluster;

// Function to initialize a point
Point point_init(double x, double y) {
    Point point;
    point.x = x;
    point.y = y;
    return point;
}

// Function to initialize a cluster
Cluster cluster_init(Point centroid, int num_points, Point *points) {
    Cluster cluster;
    cluster.centroid = centroid;
    cluster.num_points = num_points;
    cluster.points = points;
    return cluster;
}

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to assign a point to the nearest cluster
Cluster *assign_point(Point point, Cluster *clusters, int num_clusters) {
    double min_distance = INFINITY;
    Cluster *nearest_cluster = NULL;

    for (int i = 0; i < num_clusters; i++) {
        double distance_to_centroid = distance(point, clusters[i].centroid);
        if (distance_to_centroid < min_distance) {
            min_distance = distance_to_centroid;
            nearest_cluster = &clusters[i];
        }
    }

    return nearest_cluster;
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
void k_means(Point *points, int num_points, int num_clusters, int max_iterations) {
    // Initialize clusters
    Cluster *clusters = (Cluster *)malloc(sizeof(Cluster) * num_clusters);
    for (int i = 0; i < num_clusters; i++) {
        clusters[i] = cluster_init(points[i], 1, &points[i]);
    }

    // Iterate over the points and assign them to the nearest cluster
    for (int iteration = 0; iteration < max_iterations; iteration++) {
        for (int i = 0; i < num_points; i++) {
            Cluster *nearest_cluster = assign_point(points[i], clusters, num_clusters);
            nearest_cluster->num_points++;
            realloc(nearest_cluster->points, sizeof(Point) * nearest_cluster->num_points);
            nearest_cluster->points[nearest_cluster->num_points - 1] = points[i];
        }

        // Update the centroids of the clusters
        for (int i = 0; i < num_clusters; i++) {
            update_centroid(&clusters[i]);
        }
    }

    // Print the clusters
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    // Free the clusters
    for (int i = 0; i < num_clusters; i++) {
        free(clusters[i].points);
    }
    free(clusters);
}

int main() {
    // Data points
    Point points[] = {
        point_init(1, 2),
        point_init(3, 4),
        point_init(5, 6),
        point_init(7, 8),
        point_init(9, 10),
    };

    // Number of data points
    int num_points = sizeof(points) / sizeof(points[0]);

    // Number of clusters
    int num_clusters = 3;

    // Maximum number of iterations
    int max_iterations = 100;

    // Perform k-means clustering
    k_means(points, num_points, num_clusters, max_iterations);

    return 0;
}