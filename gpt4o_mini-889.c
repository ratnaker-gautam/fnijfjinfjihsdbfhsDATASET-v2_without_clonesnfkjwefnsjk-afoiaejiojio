//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2 // We are working in 2-D space

typedef struct {
    double data[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(Point a, Point b) {
    double sum = 0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.data[i] - b.data[i], 2);
    }
    return sqrt(sum);
}

// Function to initialize clusters with random centroids
void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].point_count = 0;
    }
}

// Function to assign points to the closest cluster
void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count] = points[i];
        clusters[cluster_index].point_count++;
    }
}

// Function to update the centroids of the clusters
void update_cluster_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum[DIMENSIONS] = {0};
        for (int j = 0; j < clusters[i].point_count; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                sum[d] += clusters[i].points[j].data[d];
            }
        }

        for (int d = 0; d < DIMENSIONS; d++) {
            if (clusters[i].point_count > 0) {
                clusters[i].centroid.data[d] = sum[d] / clusters[i].point_count;
            }
        }

        clusters[i].point_count = 0; // Reset point count for the next iteration
    }
}

// Function to check if centroids have changed
int has_centroids_changed(Cluster clusters[], Cluster old_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        for (int d = 0; d < DIMENSIONS; d++) {
            if (clusters[i].centroid.data[d] != old_clusters[i].centroid.data[d]) {
                return 1; // Centroids changed
            }
        }
    }
    return 0; // No change
}

int main() {
    Point points[MAX_POINTS] = {
        {{1.0, 2.0}}, {{1.5, 1.8}}, {{5.0, 8.0}}, {{8.0, 8.0}},
        {{1.0, 0.6}}, {{9.0, 11.0}}, {{8.0, 2.0}}, {{10.0, 2.0}},
        {{9.0, 3.0}}
    };
    int num_points = 9;
    int k = 3; // Number of clusters

    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];

    srand(time(NULL)); // Seed the random number generator

    // Initialize clusters with random centroids
    initialize_clusters(clusters, k, points, num_points);

    // Main K-Means loop
    do {
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Store old centroids
        }

        // Assign points to the nearest clusters
        assign_points_to_clusters(points, num_points, clusters, k);

        // Update centroids
        update_cluster_centroids(clusters, k);

    } while (has_centroids_changed(clusters, old_clusters, k));
    
    // Print final cluster centroids and points
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%lf, %lf)\n", clusters[i].centroid.data[0], clusters[i].centroid.data[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%lf, %lf)\n", clusters[i].points[j].data[0], clusters[i].points[j].data[1]);
        }
    }
    return 0;
}