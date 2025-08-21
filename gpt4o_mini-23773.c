//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
    Point points[MAX_POINTS];
} Cluster;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(Point a, Point b) {
    double distance = 0.0;
    for(int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

// Function to initialize random points
void initialize_points(Point *points, int num_points) {
    srand(time(NULL));
    for(int i = 0; i < num_points; i++) {
        for(int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (double)(rand() % 100) / 10;  // Random coordinates between 0 and 10
        }
    }
}

// Function to initialize clusters
void initialize_clusters(Cluster *clusters, Point *points, int num_clusters) {
    for(int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i];  // Initially random centroids
        clusters[i].size = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for(int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for(int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if(distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        // Add point to the cluster
        clusters[cluster_index].points[clusters[cluster_index].size++] = points[i];
    }
}

// Function to update cluster centroids
void update_centroids(Cluster *clusters, int num_clusters) {
    for(int i = 0; i < num_clusters; i++) {
        if (clusters[i].size == 0) continue;  // Avoid division by zero
        for(int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for(int k = 0; k < clusters[i].size; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].size;  // Average coordinates
        }
    }
}

// Function to print clusters and their points
void print_clusters(Cluster *clusters, int num_clusters) {
    for(int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points in this cluster:\n");
        for(int j = 0; j < clusters[i].size; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    int num_points = 20;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, points, num_clusters);

    int iterations = 10;
    for(int iter = 0; iter < iterations; iter++) {
        for(int j = 0; j < num_clusters; j++) {
            clusters[j].size = 0;  // Reset cluster sizes
        }
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);
    }

    print_clusters(clusters, num_clusters);
    return 0;
}