//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

void init_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coords[j] = rand() % 100; // Random points in a range of 0 to 99
        }
    }
}

double calculate_distance(Point p1, Point p2) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(p1.coords[i] - p2.coords[i], 2);
    }
    return sqrt(distance);
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = DBL_MAX;
        int cluster_index = 0;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].num_points; k++) {
                sum += clusters[i].points[k].coords[j];
            }
            if (clusters[i].num_points > 0) {
                clusters[i].centroid.coords[j] = sum / clusters[i].num_points;
            }
            clusters[i].num_points = 0; // Reset for next assignment
        }
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double distance = calculate_distance(old_clusters[i].centroid, new_clusters[i].centroid);
        if (distance > 0.0001) { // Check for a small enough difference
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf(" Centroid: (");
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf ", clusters[i].centroid.coords[j]);
        }
        printf(")\n Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%lf ", clusters[i].points[j].coords[0]);
            printf("%lf)\n", clusters[i].points[j].coords[1]);
        }
        printf("\n");
    }
}

int main() {
    // Initialization of random seed
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 30;
    int num_clusters = 3;
    
    // Step 1: Initialize points
    init_points(points, num_points);
    
    // Step 2: Randomly choose initial centroids
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].num_points = 0; // Reset count
    }
    
    // Step 3: Start the k-means clustering process
    int iteration = 0;
    while (1) {
        iteration++;
        Cluster old_clusters[MAX_CLUSTERS];
        
        // Copy current clusters for convergence check
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i];
        }
        
        // Assign points to the nearest cluster
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        
        // Update centroids
        update_centroids(clusters, num_clusters);
        
        // Check for convergence
        if (has_converged(old_clusters, clusters, num_clusters)) {
            printf("Converged after %d iterations\n", iteration);
            break;
        }
    }
    
    // Print the resulting clusters
    print_clusters(clusters, num_clusters);
    
    return 0;
}