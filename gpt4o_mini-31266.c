//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point points[], int n);
void initialize_clusters(Cluster clusters[], int k, Point points[], int n);
void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k);
void update_centroids(Cluster clusters[], int k);
double calculate_distance(Point a, Point b);
int check_convergence(Cluster clusters[], int old_k, int k);
void print_clusters(Cluster clusters[], int k);

int main() {
    int n = 20;  // Number of points
    int k = 3;   // Number of clusters
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    
    initialize_points(points, n);
    initialize_clusters(clusters, k, points, n);
    
    int iterations = 0;
    int converged = 0;

    while (!converged) {
        assign_points_to_clusters(points, n, clusters, k);
        update_centroids(clusters, k);
        
        iterations++;
        printf("Iteration %d:\n", iterations);
        print_clusters(clusters, k);

        if(iterations > 1) {
            converged = check_convergence(clusters, iterations - 1, k);
        }
    }

    return 0;
}

void initialize_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = rand() % 100; // X-coordinate
        points[i].coordinates[1] = rand() % 100; // Y-coordinate
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i % n]; // Initial centroids 
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for the clusters
    }

    for (int i = 0; i < n; i++) {
        double min_distance = INT_MAX;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0.0, sum_y = 0.0;
        int count = clusters[i].point_count;

        if (count == 0) continue;
        
        for (int j = 0; j < count; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        clusters[i].centroid.coordinates[0] = sum_x / count;
        clusters[i].centroid.coordinates[1] = sum_y / count;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

int check_convergence(Cluster clusters[], int old_k, int k) {
    for (int i = 0; i < k; i++) {
        double previous_x = clusters[i].centroid.coordinates[0];
        double previous_y = clusters[i].centroid.coordinates[1];

        double new_x = clusters[i].centroid.coordinates[0];
        double new_y = clusters[i].centroid.coordinates[1];
        
        if (fabs(previous_x - new_x) > 1e-5 || fabs(previous_y - new_y) > 1e-5) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f), Points: ", i + 1, 
               clusters[i].centroid.coordinates[0], 
               clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("(%.2f, %.2f) ", clusters[i].points[j].coordinates[0], 
                   clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}