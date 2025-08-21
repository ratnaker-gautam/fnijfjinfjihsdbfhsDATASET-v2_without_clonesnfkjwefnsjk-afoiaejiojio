//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct Point {
    double coordinates[DIMENSIONS];
} Point;

typedef struct Cluster {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function prototypes
void initialize_points(Point points[], int n);
void initialize_clusters(Cluster clusters[], int k, Point points[], int n);
double distance(Point a, Point b);
int assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k);
void update_centroids(Cluster clusters[], int k);
void print_clusters(Cluster clusters[], int k);
void visualize_clusters(Cluster clusters[], int k);

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20;    // Number of points
    int num_clusters = 3;    // Number of clusters
    int iterations = 10;

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);

    for (int iter = 0; iter < iterations; iter++) {
        printf("Iteration %d:\n", iter + 1);
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);
        print_clusters(clusters, num_clusters);
        visualize_clusters(clusters, num_clusters);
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
        clusters[i].centroid = points[rand() % n];
        clusters[i].point_count = 0;
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

int assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }
    
    for (int i = 0; i < n; i++) {
        double min_dist = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }

    return 0;
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0.0;
        double sum_y = 0.0;

        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        if (clusters[i].point_count != 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].point_count;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].point_count;
        }
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%lf, %lf) has %d points\n", 
            i + 1, 
            clusters[i].centroid.coordinates[0], 
            clusters[i].centroid.coordinates[1], 
            clusters[i].point_count);
    }
}

void visualize_clusters(Cluster clusters[], int k) {
    // This function just a placeholder for visual representation
    printf("\nVisualizing Clusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d - Centroid at (%.2f,%.2f): \n", i + 1, 
            clusters[i].centroid.coordinates[0], 
            clusters[i].centroid.coordinates[1]);

        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("\tPoint(%lf, %lf)\n", 
                clusters[i].points[j].coordinates[0], 
                clusters[i].points[j].coordinates[1]);
        }
    }
    printf("-------------------------\n\n");
}