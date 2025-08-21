//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function to calculate Euclidean distance between two points
double euclidean_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

// Function to initialize clusters by randomly selecting centroids
void initialize_clusters(Cluster clusters[], Point points[], int k, int n) {
    for (int i = 0; i < k; i++) {
        int rand_index = rand() % n;
        clusters[i].centroid = points[rand_index];
        clusters[i].point_count = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Cluster clusters[], Point points[], int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count
    }
    
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;
        
        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        // Assign the point to the nearest cluster
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

// Function to update the positions of the centroids
void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int p = 0; p < clusters[i].point_count; p++) {
                sum += clusters[i].points[p].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].point_count;
        }
    }
}

// Function to check convergence
int has_converged(Cluster clusters[], Cluster old_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (euclidean_distance(clusters[i].centroid, old_clusters[i].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

// Main k-means clustering algorithm
void k_means(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, points, k, n);
    
    int iterations = 0;
    while (1) {
        // Save old cluster centroids for convergence check
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i];
        }
        
        // Assign points to the nearest cluster
        assign_points_to_clusters(clusters, points, n, k);
        
        // Update the centroids of the clusters
        update_centroids(clusters, k);
        
        // Check for convergence
        if (has_converged(clusters, old_clusters, k)) {
            break;
        }
        
        iterations++;
    }
    
    // Print final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\nPoints:\n");
        for (int p = 0; p < clusters[i].point_count; p++) {
            printf("(%lf, %lf)\n", clusters[i].points[p].coordinates[0], clusters[i].points[p].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    // Sample points (x, y coordinates)
    Point points[MAX_POINTS] = {
        {{1.0, 2.0}}, {{1.5, 1.8}}, {{5.0, 8.0}}, {{8.0, 8.0}}, 
        {{1.0, 0.6}}, {{9.0, 11.0}}, {{8.0, 2.0}}, {{10.0, 2.0}}, 
        {{9.0, 3.0}}, {{5.0, 4.0}}, {{5.0, 7.0}}, {{6.0, 5.0}}
    };

    int n = 12; // Number of points
    int k = 3;  // Number of clusters

    k_means(points, n, k); // Run k-means clustering algorithm

    return 0;
}