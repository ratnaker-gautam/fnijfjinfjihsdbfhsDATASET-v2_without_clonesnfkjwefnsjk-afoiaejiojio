//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define K 3 // Number of clusters
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    float x[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int num_points; 
    Point points[MAX_POINTS]; // To store points belonging to this centroid
} Cluster;

float EuclideanDistance(Point a, Point b) {
    float distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += (a.x[i] - b.x[i]) * (a.x[i] - b.x[i]);
    }
    return sqrt(distance);
}

void InitializeClusters(Cluster clusters[K], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x[0] = rand() % 100;  // Random x coordinate
        clusters[i].centroid.x[1] = rand() % 100;  // Random y coordinate
        clusters[i].num_points = 0; // Reset point count
    }
}

void AssignPointsToClusters(Point points[], int num_points, Cluster clusters[K]) {
    for (int i = 0; i < num_points; i++) {
        float min_distance = __FLT_MAX__;
        int cluster_index = -1;

        for (int j = 0; j < K; j++) {
            float distance = EuclideanDistance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        // Assign point to the nearest cluster
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void UpdateCentroids(Cluster clusters[K]) {
    for (int i = 0; i < K; i++) {
        if (clusters[i].num_points == 0) continue; // Avoid division by zero
        for (int j = 0; j < DIMENSIONS; j++) {
            float sum = 0.0;
            for (int k = 0; k < clusters[i].num_points; k++) {
                sum += clusters[i].points[k].x[j];
            }
            clusters[i].centroid.x[j] = sum / clusters[i].num_points;
        }
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    Point points[MAX_POINTS];
    Cluster clusters[K];

    // Generate random points
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x[0] = rand() % 100;  // Random x coordinate
        points[i].x[1] = rand() % 100;  // Random y coordinate
    }

    // Initialize clusters
    InitializeClusters(clusters, K);

    // K-Means Algorithm
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Reset clusters before assignment
        for (int i = 0; i < K; i++) {
            clusters[i].num_points = 0;
        }

        AssignPointsToClusters(points, MAX_POINTS, clusters);
        UpdateCentroids(clusters);
    }
    
    // Print cluster results
    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x[0], clusters[i].centroid.x[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("   Point(%d): (%.2f, %.2f)\n", j + 1, clusters[i].points[j].x[0], clusters[i].points[j].x[1]);
        }
        printf("\n");
    }

    return 0;
}