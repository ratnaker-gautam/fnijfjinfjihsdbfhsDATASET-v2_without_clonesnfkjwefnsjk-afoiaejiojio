//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define DISTANCE_THRESHOLD 0.001

typedef struct Point {
    double coordinates[DIMENSIONS];
} Point;

typedef struct Cluster {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.coordinates[0], p.coordinates[1]);
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % n]; // Randomly select initial centroids
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;
        
        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].point_count] = points[i];
        clusters[cluster_index].point_count++;
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count > 0) {
            double sum_x = 0, sum_y = 0;
            for (int j = 0; j < clusters[i].point_count; j++) {
                sum_x += clusters[i].points[j].coordinates[0];
                sum_y += clusters[i].points[j].coordinates[1];
            }
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].point_count;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].point_count;
        }
    }
}

int check_convergence(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double distance = calculate_distance(old_clusters[i].centroid, new_clusters[i].centroid);
        if (distance > DISTANCE_THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void k_means(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, n);
    
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Keep old clusters to check for convergence
        Cluster old_clusters[MAX_CLUSTERS];
        memcpy(old_clusters, clusters, sizeof(clusters));

        // Clear previous assignments
        for (int j = 0; j < k; j++) {
            clusters[j].point_count = 0;
        }

        // Assign points to clusters
        assign_points_to_clusters(points, n, clusters, k);

        // Update centroids
        update_centroids(clusters, k);

        // Check for convergence
        if (check_convergence(old_clusters, clusters, k)) {
            printf("Clustering converged after %d iterations.\n", iteration + 1);
            break;
        }
    }
    
    // Output the clusters
    for (int j = 0; j < k; j++) {
        printf("Cluster %d:\n", j + 1);
        printf("Centroid: ");
        print_point(clusters[j].centroid);
        printf("Points:\n");
        for (int l = 0; l < clusters[j].point_count; l++) {
            print_point(clusters[j].points[l]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int n = 20; // Number of points
    int k = 3;  // Number of clusters

    Point points[MAX_POINTS] = {
        {{1.0, 2.0}},
        {{1.5, 1.8}},
        {{5.0, 8.0}},
        {{8.0, 8.0}},
        {{1.0, 0.6}},
        {{9.0, 11.0}},
        {{8.0, 2.0}},
        {{10.0, 2.0}},
        {{9.0, 3.0}},
        {{1.0, 7.0}},
        {{5.0, 1.0}},
        {{5.0, 7.0}},
        {{1.0, 1.0}},
        {{0.5, 0.5}},
        {{5.5, 6.5}},
        {{8.5, 9.5}},
        {{3.0, 6.0}},
        {{2.0, 3.0}},
        {{4.0, 7.4}},
        {{3.5, 8.5}},
        {{0.0, 1.0}}
    };

    k_means(points, n, k);
    return 0;
}