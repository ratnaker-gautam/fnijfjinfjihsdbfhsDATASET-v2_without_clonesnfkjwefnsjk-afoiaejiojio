//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

void initialize_points(Point points[], int num_points) {
    srand(time(0));
    for (int i = 0; i < num_points; ++i) {
        points[i].coordinates[0] = (double)(rand() % 100) / 10.0; // x coordinate
        points[i].coordinates[1] = (double)(rand() % 100) / 10.0; // y coordinate
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; ++i) {
        clusters[i].centroid = points[i % num_points]; // Assign initial centroids randomly
        clusters[i].count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; ++i) {
        double min_distance = calculate_distance(points[i], clusters[0].centroid);
        int closest_cluster = 0;
        for (int j = 1; j < num_clusters; ++j) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        if (clusters[closest_cluster].count != i) {
            changes++;
        }
        clusters[closest_cluster].count++;
    }
    return changes;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; ++i) {
        if (clusters[i].count == 0) continue;
        clusters[i].centroid.coordinates[0] = 0;
        clusters[i].centroid.coordinates[1] = 0;
        clusters[i].count = 0; // Reset count for next iteration
    }
}

void run_kmeans(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        int changes = assign_points_to_clusters(points, num_points, clusters, num_clusters);
        if (changes == 0) break; // No changes means convergence
        update_centroids(clusters, num_clusters);
        iterations++;
    }
}

void print_clusters(Cluster clusters[], int num_clusters) {
    printf("Clusters:\n");
    for (int i = 0; i < num_clusters; ++i) {
        printf("Cluster %d: Centroid (%.2f, %.2f)\n", 
               i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
    }
}

int main() {
    int num_points = 50;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);
    run_kmeans(points, num_points, clusters, num_clusters);
    print_clusters(clusters, num_clusters);

    return 0;
}