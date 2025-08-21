//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point *points;
} Cluster;

// Function to calculate the Euclidean distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to assign a point to the closest cluster
int assign_cluster(Point point, Cluster *clusters, int num_clusters) {
    int closest_cluster = -1;
    double closest_distance = INFINITY;

    for (int i = 0; i < num_clusters; i++) {
        double dist = distance(point, clusters[i].centroid);
        if (dist < closest_distance) {
            closest_cluster = i;
            closest_distance = dist;
        }
    }

    return closest_cluster;
}

// Function to update the centroid of a cluster
void update_centroid(Cluster *cluster) {
    double x = 0;
    double y = 0;

    for (int i = 0; i < cluster->num_points; i++) {
        x += cluster->points[i].x;
        y += cluster->points[i].y;
    }

    cluster->centroid.x = x / cluster->num_points;
    cluster->centroid.y = y / cluster->num_points;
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
        int cluster = assign_cluster(points[i], clusters, num_clusters);
        clusters[cluster].points[clusters[cluster].num_points++] = points[i];
    }

    // Update centroids
    for (int i = 0; i < num_clusters; i++) {
        update_centroid(&clusters[i]);
    }

    // Repeat until convergence
    int converged = 0;
    while (!converged) {
        // Assign points to clusters
        for (int i = 0; i < num_points; i++) {
            int cluster = assign_cluster(points[i], clusters, num_clusters);
            clusters[cluster].points[clusters[cluster].num_points++] = points[i];
        }

        // Update centroids
        for (int i = 0; i < num_clusters; i++) {
            update_centroid(&clusters[i]);
        }

        // Check for convergence
        converged = 1;
        for (int i = 0; i < num_clusters; i++) {
            if (distance(clusters[i].centroid, clusters[i].points[0]) > 0.01) {
                converged = 0;
                break;
            }
        }
    }

    // Print cluster centroids
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: (%f, %f)\n", i, clusters[i].centroid.x, clusters[i].centroid.y);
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

    int num_points = sizeof(points) / sizeof(Point);
    int num_clusters = 3;

    // Perform k-means clustering
    kmeans(points, num_points, num_clusters);

    return 0;
}