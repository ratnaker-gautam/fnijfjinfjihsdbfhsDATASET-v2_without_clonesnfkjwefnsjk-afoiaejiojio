//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function to calculate Euclidean distance between two points
double euclidean_distance(Point* p1, Point* p2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p1->coords[i] - p2->coords[i], 2);
    }
    return sqrt(sum);
}

// Function to initialize clusters with random points
void initialize_clusters(Cluster* clusters, Point* points, int k, int total_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % total_points];
        clusters[i].point_count = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Cluster* clusters, Point* points, int total_points, int k) {
    for (int i = 0; i < total_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

// Function to update cluster centroids
void update_cluster_centroids(Cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                double sum = 0.0;
                for (int p = 0; p < clusters[i].point_count; p++) {
                    sum += clusters[i].points[p].coords[j];
                }
                clusters[i].centroid.coords[j] = sum / clusters[i].point_count;
            }
        }
    }
}

// Function to check convergence
int clusters_converged(Cluster* old_clusters, Cluster* new_clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (euclidean_distance(&old_clusters[i].centroid, &new_clusters[i].centroid) > 1e-4) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

// Main function of the k-means clustering algorithm
void k_means(Point* points, int total_points, int k, int max_iterations) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];
    int iteration = 0;

    // Initialize clusters
    initialize_clusters(clusters, points, k, total_points);

    do {
        // Store old centroids for convergence check
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i];
            clusters[i].point_count = 0; // Reset point count for the new iteration
        }

        // Assign points to the nearest cluster
        assign_points_to_clusters(clusters, points, total_points, k);
        
        // Update the centroid positions
        update_cluster_centroids(clusters, k);

        iteration++;

    } while (iteration < max_iterations && !clusters_converged(old_clusters, clusters, k));

    // Print final centroids and assigned points
    for (int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f", clusters[i].centroid.coords[j]);
            if (j < DIMENSIONS - 1)
                printf(", ");
        }
        printf(")\n");
        printf("Points in cluster %d:\n", i);
        for (int p = 0; p < clusters[i].point_count; p++) {
            printf(" (");
            for (int j = 0; j < DIMENSIONS; j++) {
                printf("%f", clusters[i].points[p].coords[j]);
                if (j < DIMENSIONS - 1)
                    printf(", ");
            }
            printf(")\n");
        }
    }
}

int main() {
    int total_points = 6;
    int k = 2;
    int max_iterations = 100;

    // Sample Points
    Point points[MAX_POINTS] = {
        {{1.0, 2.0}}, {{1.5, 1.8}}, {{5.0, 8.0}},
        {{8.0, 8.0}}, {{1.0, 0.6}}, {{9.0, 11.0}}
    };

    k_means(points, total_points, k, max_iterations);
    return 0;
}