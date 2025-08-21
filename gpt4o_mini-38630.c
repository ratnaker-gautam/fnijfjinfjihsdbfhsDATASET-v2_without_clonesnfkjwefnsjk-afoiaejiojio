//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

// Function prototypes
void initialize_random_points(Point points[], int num_points);
void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points);
void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters);
void update_cluster_centroids(Cluster clusters[], int num_clusters);
double calculate_distance(Point a, Point b);
int clusters_changed(Cluster clusters[], int num_clusters);

int main() {
    int num_points = 20;
    int num_clusters = 3;
    
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    printf("Retro C Clustering Algorithm Simulation\n");
    printf("Number of Points: %d, Number of Clusters: %d\n\n", num_points, num_clusters);

    // Initialize random points
    initialize_random_points(points, num_points);
    
    // Initialize clusters
    initialize_clusters(clusters, num_clusters, points, num_points);

    int iteration = 0;
    int changed;

    do {
        printf("Iteration #%d:\n", ++iteration);
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_cluster_centroids(clusters, num_clusters);
        changed = clusters_changed(clusters, num_clusters);
    } while (changed);
    
    // Final output
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf(" - (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
    
    return 0;
}

void initialize_random_points(Point points[], int num_points) {
    srand(42); // For reproducibility
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = rand() % 100 + 1; // Random x between 1 and 100
        points[i].coordinates[1] = rand() % 100 + 1; // Random y between 1 and 100
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
    printf("\n");
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points]; // Randomly choose initial centroid
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < num_points; i++) {
        int best_cluster = 0;
        double min_distance = calculate_distance(points[i], clusters[0].centroid);

        for (int j = 1; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                best_cluster = j;
            }
        }

        clusters[best_cluster].points[clusters[best_cluster].point_count++] = points[i]; // Assign point to the found cluster
    }
}

void update_cluster_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].point_count == 0) continue; // Skip empty clusters

        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        clusters[i].centroid.coordinates[0] = sum_x / clusters[i].point_count;
        clusters[i].centroid.coordinates[1] = sum_y / clusters[i].point_count;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

int clusters_changed(Cluster clusters[], int num_clusters) {
    // Check if centroids have changed
    static Cluster previous_clusters[MAX_CLUSTERS];

    for (int i = 0; i < num_clusters; i++) {
        if (previous_clusters[i].centroid.coordinates[0] != clusters[i].centroid.coordinates[0] ||
            previous_clusters[i].centroid.coordinates[1] != clusters[i].centroid.coordinates[1]) {
            previous_clusters[i] = clusters[i]; // Update previous cluster centroid
            return 1; // Return true if any cluster changed
        }
    }
    return 0; // Return false if no clusters changed
}