//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.0001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point points[], int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (double)(rand() % 100) / 10; // Random values between 0 and 10
        }
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int cluster_count, int point_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid = points[i];  // Initialize centroids with the first few points
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point p1, Point p2) {
    double distance = 0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(p1.coordinates[i] - p2.coordinates[i], 2);
    }
    return sqrt(distance);
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int point_count, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].point_count = 0; // Reset the point count for each cluster
    }

    for (int i = 0; i < point_count; i++) {
        double min_distance = __DBL_MAX__;
        int closest_cluster = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        clusters[closest_cluster].points[clusters[closest_cluster].point_count] = points[i];
        clusters[closest_cluster].point_count++;
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count == 0) {
            continue; // Avoid division by zero if no points are assigned
        }
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = 0;
        }
        for (int j = 0; j < clusters[i].point_count; j++) {
            for (int k = 0; k < DIMENSIONS; k++) {
                clusters[i].centroid.coordinates[k] += clusters[i].points[j].coordinates[k];
            }
        }
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] /= clusters[i].point_count; // Calculate average
        }
    }
}

int has_converged(Cluster previous[], Cluster current[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (calculate_distance(previous[i].centroid, current[i].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void k_means(Point points[], int point_count, int cluster_count) {
    Cluster clusters[MAX_CLUSTERS], previous_clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, points, cluster_count, point_count);

    int iteration = 0;
    while (iteration < MAX_ITERATIONS) {
        // Copy current clusters to previous for convergence checking
        for (int i = 0; i < cluster_count; i++) {
            previous_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(points, clusters, point_count, cluster_count);
        update_centroids(clusters, cluster_count);

        if (has_converged(previous_clusters, clusters, cluster_count)) {
            break; // Algorithm has converged
        }

        iteration++;
    }
}

// Utility function to print the clusters
void print_clusters(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d:\n", i);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    int point_count = 20; // You can change this value as necessary
    int cluster_count = 3;

    initialize_points(points, point_count);
    k_means(points, point_count, cluster_count);
    
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, points, cluster_count, point_count);
    assign_points_to_clusters(points, clusters, point_count, cluster_count);

    print_clusters(clusters, cluster_count);

    return 0;
}