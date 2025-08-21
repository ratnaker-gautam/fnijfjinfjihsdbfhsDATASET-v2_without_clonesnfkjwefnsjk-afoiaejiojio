//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.01

typedef struct {
    double data[DIMENSIONS];
    int cluster_id;
} DataPoint;

typedef struct {
    double centroid[DIMENSIONS];
    int point_count;
} Cluster;

void generate_data(DataPoint *points, int n) {
    for (int i = 0; i < n; i++) {
        points[i].data[0] = (rand() % 100) / 10.0; // X coordinate
        points[i].data[1] = (rand() % 100) / 10.0; // Y coordinate
        points[i].cluster_id = -1; // Not yet assigned
    }
}

double euclidean_distance(double *a, double *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

void assign_clusters(DataPoint *points, Cluster *clusters, int n, int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int cluster_id = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i].data, clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_id = j;
            }
        }

        points[i].cluster_id = cluster_id;
    }
}

void update_centroids(DataPoint *points, Cluster *clusters, int n, int k) {
    for (int j = 0; j < k; j++) {
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[j].centroid[d] = 0; // Reset centroid
        }
        clusters[j].point_count = 0; // Reset point count
    }

    for (int i = 0; i < n; i++) {
        int cluster_id = points[i].cluster_id;
        if (cluster_id != -1) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[cluster_id].centroid[d] += points[i].data[d];
            }
            clusters[cluster_id].point_count++;
        }
    }

    for (int j = 0; j < k; j++) {
        if (clusters[j].point_count > 0) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[j].centroid[d] /= clusters[j].point_count; // Compute the average for centroid
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    DataPoint points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int n = 50; // Number of data points
    int k = 3; // Number of clusters

    // Generate random data points
    generate_data(points, n);

    // Initialize random centroids
    for (int j = 0; j < k; j++) {
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[j].centroid[d] = (rand() % 100) / 10.0;
        }
        clusters[j].point_count = 0;
    }

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        assign_clusters(points, clusters, n, k);
        update_centroids(points, clusters, n, k);

        // Output current cluster assignment
        printf("Iteration %d:\n", iter + 1);
        for (int i = 0; i < n; i++) {
            printf("Point %d: Cluster %d\n", i, points[i].cluster_id);
        }
        printf("\n");
    }

    return 0;
}