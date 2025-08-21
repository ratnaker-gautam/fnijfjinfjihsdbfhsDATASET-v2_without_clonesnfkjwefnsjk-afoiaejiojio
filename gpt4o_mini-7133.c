//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int points_count;
} Cluster;

void initialize_clusters(Cluster clusters[], int num_clusters, int num_points, Point points[]) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points]; // Randomly initialize centroids
        clusters[i].points_count = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void assign_points_to_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].points_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].points_count == 0) continue; // Skip empty clusters
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].points_count; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].points_count;
        }
        // Reset points_count for next iteration
        clusters[i].points_count = 0;
    }
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf(" Centroid: (");
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
        printf(" Points:\n");
        for (int k = 0; k < clusters[i].points_count; k++) {
            printf("  (%lf, %lf)\n", clusters[i].points[k].coordinates[0], clusters[i].points[k].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    srand((unsigned)time(NULL)); // Seed for random number generation

    int num_points = 50;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (rand() % 100) / 100.0 * 100; // X coordinate
        points[i].coordinates[1] = (rand() % 100) / 100.0 * 100; // Y coordinate
    }

    initialize_clusters(clusters, num_clusters, num_points, points);

    // K-means clustering
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(clusters, num_clusters, points, num_points);
        update_centroids(clusters, num_clusters);
    }

    // Print the results
    print_clusters(clusters, num_clusters);

    return 0;
}