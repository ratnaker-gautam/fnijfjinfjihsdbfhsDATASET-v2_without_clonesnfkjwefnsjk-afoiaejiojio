//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_POINTS     100
#define NUM_CLUSTERS   3
#define MAX_ITERATIONS 100
#define DIMENSIONS     2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    int id;
    double coordinates[DIMENSIONS];
} Centroid;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = rand() % 100; // Random points in range [0, 99]
        }
    }
}

void initialize_centroids(Centroid centroids[], Point points[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        centroids[i].id = i;
        for (int j = 0; j < DIMENSIONS; j++) {
            centroids[i].coordinates[j] = points[rand() % NUM_POINTS].coordinates[j]; // Randomly select from points
        }
    }
}

double euclidean_distance(Point p, Centroid c) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p.coordinates[i] - c.coordinates[i], 2);
    }
    return sqrt(sum);
}

void assign_clusters(Point points[], Centroid centroids[], int clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = __DBL_MAX__;
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                clusters[i] = j;
            }
        }
    }
}

void update_centroids(Point points[], Centroid centroids[], int clusters[], int num_points, int num_clusters) {
    int count[NUM_CLUSTERS] = {0}; // Count of points in each cluster
    double sum[NUM_CLUSTERS][DIMENSIONS] = {0}; // Sum of coordinates for each cluster

    for (int i = 0; i < num_points; i++) {
        int cluster_id = clusters[i];
        count[cluster_id]++;
        for (int j = 0; j < DIMENSIONS; j++) {
            sum[cluster_id][j] += points[i].coordinates[j];
        }
    }

    for (int i = 0; i < num_clusters; i++) {
        if (count[i] > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                centroids[i].coordinates[j] = sum[i][j] / count[i]; // Calculate mean
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Point points[NUM_POINTS];
    Centroid centroids[NUM_CLUSTERS];
    int clusters[NUM_POINTS];
    int iterations = 0;

    initialize_points(points, NUM_POINTS);
    initialize_centroids(centroids, points, NUM_CLUSTERS);

    for (iterations = 0; iterations < MAX_ITERATIONS; iterations++) {
        assign_clusters(points, centroids, clusters, NUM_POINTS, NUM_CLUSTERS);
        update_centroids(points, centroids, clusters, NUM_POINTS, NUM_CLUSTERS);
    }

    // Output results
    printf("Iterations ran: %d\n", iterations);
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Centroid %d: (%f, %f)\n", centroids[i].id, centroids[i].coordinates[0], centroids[i].coordinates[1]);
    }
    
    // Optionally print clusters
    printf("\nClusters:\n");
    for (int i = 0; i < NUM_POINTS; i++) {
        printf("Point (%f, %f) is in Cluster %d\n", points[i].coordinates[0], points[i].coordinates[1], clusters[i]);
    }

    return 0;
}