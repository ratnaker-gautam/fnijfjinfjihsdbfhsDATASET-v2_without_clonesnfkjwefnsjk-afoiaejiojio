//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_POINTS 10
#define DIMENSIONS 2
#define MAX_ITER 100
#define K 3 // Number of clusters

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int clusterSize;
    Point points[NUM_POINTS];
} Cluster;

void initializePoints(Point points[]) {
    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].coordinates[0] = (double)(rand() % 100); // X
        points[i].coordinates[1] = (double)(rand() % 100); // Y
    }
}

void initializeClusters(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        clusters[i].centroid.coordinates[0] = (double)(rand() % 100);
        clusters[i].centroid.coordinates[1] = (double)(rand() % 100);
        clusters[i].clusterSize = 0;
    }
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p1.coordinates[0] - p2.coordinates[0], 2) + 
                pow(p1.coordinates[1] - p2.coordinates[1], 2));
}

void assignPointsToClusters(Point points[], Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        clusters[i].clusterSize = 0; // Reset cluster size
    }

    for (int i = 0; i < NUM_POINTS; i++) {
        double minDistance = INFINITY;
        int clusterIndex = 0;

        for (int j = 0; j < K; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].points[clusters[clusterIndex].clusterSize] = points[i];
        clusters[clusterIndex].clusterSize++;
    }
}

void updateCentroids(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        if (clusters[i].clusterSize == 0) continue; // Avoid division by zero

        clusters[i].centroid.coordinates[0] = 0;
        clusters[i].centroid.coordinates[1] = 0;

        for (int j = 0; j < clusters[i].clusterSize; j++) {
            clusters[i].centroid.coordinates[0] += clusters[i].points[j].coordinates[0];
            clusters[i].centroid.coordinates[1] += clusters[i].points[j].coordinates[1];
        }

        clusters[i].centroid.coordinates[0] /= clusters[i].clusterSize;
        clusters[i].centroid.coordinates[1] /= clusters[i].clusterSize;
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Point points[NUM_POINTS];
    Cluster clusters[K];

    initializePoints(points);
    initializeClusters(clusters);
    
    printf("Initial Points:\n");
    for (int i = 0; i < NUM_POINTS; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }

    for (int iter = 0; iter < MAX_ITER; iter++) {
        assignPointsToClusters(points, clusters);
        updateCentroids(clusters);
    }

    printf("\nClusters after K-means:\n");
    for (int i = 0; i < K; i++) {
        printf("Cluster %d (Centroid: %.2f, %.2f) has %d points:\n", 
               i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1], clusters[i].clusterSize);
        for (int j = 0; j < clusters[i].clusterSize; j++) {
            printf(" - (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }

    return 0;
}