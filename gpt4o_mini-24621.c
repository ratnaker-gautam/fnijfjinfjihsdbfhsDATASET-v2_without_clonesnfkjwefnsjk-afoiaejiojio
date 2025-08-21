//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point points[MAX_POINTS];
} Cluster;

// Function to calculate the distance between two points
double calculate_distance(Point a, Point b) {
    return sqrt(pow((a.x - b.x), 2) + pow((a.y - b.y), 2));
}

// Function to initialize clusters by randomly selecting centroids
void initialize_clusters(Cluster clusters[], Point points[], int num_points, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].num_points = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < num_clusters; j++) {
            double dist = calculate_distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }

        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

// Function to update the centroids of the clusters
void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0.0, sum_y = 0.0;
        
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
    }
}

// Function to check if the centroids have changed
int centroids_changed(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x || 
            old_clusters[i].centroid.y != new_clusters[i].centroid.y) {
            return 1;
        }
    }
    return 0;
}

// Function to perform K-means clustering
void kmeans(Point points[], int num_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];

    // Step 1: Initialize clusters
    initialize_clusters(clusters, points, num_points, num_clusters);

    // Step 2: Begin Iterative Process
    int iter = 0;
    do {
        // Copy the current clusters to compare later
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i];
            clusters[i].num_points = 0; // Clear previous points
        }

        // Assign points to clusters
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        
        // Update centroids
        update_centroids(clusters, num_clusters);

        iter++;
    } while (centroids_changed(old_clusters, clusters, num_clusters));

    printf("K-means completed in %d iterations.\n", iter);
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid at (%.2f, %.2f) with %d points\n", 
                i + 1, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].num_points);
    }
}

int main() {
    srand((unsigned)time(NULL));

    int num_points = 20;            // Number of data points to cluster
    int num_clusters = 3;          // Number of clusters
    Point points[MAX_POINTS];

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }

    // Perform K-means clustering on the generated points
    kmeans(points, num_points, num_clusters);

    return 0;
}