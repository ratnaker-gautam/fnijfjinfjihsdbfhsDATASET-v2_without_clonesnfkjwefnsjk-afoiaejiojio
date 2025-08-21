//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

void initialize_clusters(Cluster clusters[], Point points[], int k, int total_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % total_points];  // Initialize centroid randomly from points
        clusters[i].count = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(sum);
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int k, int total_points) {
    int changed = 0;
    
    for (int i = 0; i < total_points; i++) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);
        
        for (int j = 1; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        if (clusters[closest_cluster].count != i) {
            changed++; // Point has changed cluster
        }
        
        clusters[closest_cluster].count = i; // Assign point to cluster
    }

    return changed;
}

void update_centroids(Cluster clusters[], int k, Point points[], int total_points) {
    for (int i = 0; i < k; i++) {
        double sum[DIMENSIONS] = {0.0};
        int count = 0;

        for (int j = 0; j < total_points; j++) {
            if (clusters[i].count == j) {
                for (int d = 0; d < DIMENSIONS; d++) {
                    sum[d] += points[j].coordinates[d];
                }
                count++;
            }
        }

        if (count > 0) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[i].centroid.coordinates[d] = sum[d] / count; // Update the centroid
            }
        }
    }
}

void kmeans_clustering(Point points[], int total_points, int k) {
    Cluster clusters[k];
    initialize_clusters(clusters, points, k, total_points);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        int changed = assign_points_to_clusters(points, clusters, k, total_points);
        if (changed == 0) {
            break; // No points changed cluster
        }
        update_centroids(clusters, k, points, total_points);
    }

    // Display results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (", i);
        for (int d = 0; d < DIMENSIONS; d++) {
            printf("%f", clusters[i].centroid.coordinates[d]);
            if (d < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    int total_points = 0;
    
    // Randomly generate points
    srand(1); // For reproducibility
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].coordinates[0] = (double)(rand() % 100) / 10; // X coordinate
        points[i].coordinates[1] = (double)(rand() % 100) / 10; // Y coordinate
        total_points++;
    }

    int k = 3; // Number of clusters
    kmeans_clustering(points, total_points, k);

    return 0;
}