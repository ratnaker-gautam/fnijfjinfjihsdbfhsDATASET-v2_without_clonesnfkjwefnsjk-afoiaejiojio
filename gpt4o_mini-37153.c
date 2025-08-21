//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define K 3

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

void initialize_points(Point points[], int n);
void initialize_clusters(Cluster clusters[], Point points[], int k);
double distance(Point a, Point b);
void assign_points_to_clusters(Point points[], Cluster clusters[], int n);
void update_centroids(Cluster clusters[], int k);
int has_converged(Cluster old_clusters[], Cluster new_clusters[], int k);

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[K];
    int n = MAX_POINTS;

    srand(time(NULL));

    // Step 1: Initialize random points
    initialize_points(points, n);

    // Step 2: Initialize clusters
    initialize_clusters(clusters, points, K);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Step 3: Save old cluster states
        Cluster old_clusters[K];
        for (int i = 0; i < K; i++) {
            old_clusters[i] = clusters[i];
        }

        // Step 4: Assign points to the nearest cluster
        assign_points_to_clusters(points, clusters, n);

        // Step 5: Update centroids of clusters
        update_centroids(clusters, K);
        
        // Step 6: Check for convergence
        if (has_converged(old_clusters, clusters, K)) {
            break;
        }
    }

    // Step 7: Output the final clusters
    printf("Final clusters:\n");
    for (int i = 0; i < K; i++) {
        printf("Cluster %d: Centroid: (%.2f, %.2f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
    }

    return 0;
}

void initialize_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = rand() % 100;
        points[i].coordinates[1] = rand() % 100;
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i]; // Initializing centroid with random points
        clusters[i].count = 0; // Reset count of assigned points
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int n) {
    for (int i = 0; i < n; i++) {
        int nearest_cluster = 0;
        double min_distance = distance(points[i], clusters[0].centroid);

        for (int j = 1; j < K; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_distance) {
                nearest_cluster = j;
                min_distance = dist;
            }
        }
        clusters[nearest_cluster].count++;
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].count > 0) { // Update only if cluster has points assigned
            clusters[i].centroid.coordinates[0] = clusters[i].centroid.coordinates[0] / clusters[i].count;
            clusters[i].centroid.coordinates[1] = clusters[i].centroid.coordinates[1] / clusters[i].count;
        }
        clusters[i].count = 0; // Reset count for the next iteration
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (distance(old_clusters[i].centroid, new_clusters[i].centroid) > 1e-5) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}