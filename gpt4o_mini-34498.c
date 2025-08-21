//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    int num_points;
} Cluster;

double euclidean_distance(Point a, Point b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point data[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
        clusters[i].centroid = data[rand() % num_points]; // Randomly assign initial centroids
    }
}

void assign_points_to_clusters(Cluster clusters[], int num_clusters, Point data[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(data[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = data[i];
    }
}

void calculate_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sums[DIMENSIONS] = {0};
        
        for (int j = 0; j < clusters[i].num_points; j++) {
            for (int k = 0; k < DIMENSIONS; k++) {
                sums[k] += clusters[i].points[j].coordinates[k];
            }
        }
        
        for (int k = 0; k < DIMENSIONS; k++) {
            if (clusters[i].num_points > 0) {
                clusters[i].centroid.coordinates[k] = sums[k] / clusters[i].num_points;
            }
        }
        
        clusters[i].num_points = 0; // Reset point count for next iteration
    }
}

int main() {
    int num_points = 10;
    int num_clusters = 3;
    Point data[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    srand(42); // Seed for reproducibility

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        data[i].coordinates[0] = (double)(rand() % 100);
        data[i].coordinates[1] = (double)(rand() % 100);
    }

    // Initialize clusters
    initialize_clusters(clusters, num_clusters, data, num_points);

    // K-means clustering algorithm
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(clusters, num_clusters, data, num_points);
        calculate_centroids(clusters, num_clusters);
    }

    // Output results
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        
        for (int j = 0; j < num_points; j++) {
            if (euclidean_distance(clusters[i].centroid, data[j]) < THRESHOLD) {
                printf("(%f, %f)\n", data[j].coordinates[0], data[j].coordinates[1]);
            }
        }
        printf("\n");
    }

    return 0;
}