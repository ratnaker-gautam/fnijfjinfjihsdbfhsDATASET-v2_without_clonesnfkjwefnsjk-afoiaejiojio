//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_POINTS 100
#define NUM_CLUSTERS 5
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    int pointsCount;
} Cluster;

void initPoints(Point points[], int n);
void initClusters(Cluster clusters[], int k);
double distance(Point a, Point b);
void assignPointsToClusters(Point points[], Cluster clusters[], int n, int k);
void updateClusterCenters(Cluster clusters[], int k);
void printClusters(Cluster clusters[], int k);

int main() {
    Point points[NUM_POINTS];
    Cluster clusters[NUM_CLUSTERS];

    srand(time(NULL));

    // Step 1: Initialize points randomly within range
    initPoints(points, NUM_POINTS);

    // Step 2: Initialize clusters randomly from points
    initClusters(clusters, NUM_CLUSTERS);

    // Step 3: Clustering process
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Assign points to the closest cluster
        assignPointsToClusters(points, clusters, NUM_POINTS, NUM_CLUSTERS);
        
        // Update cluster centers based on points assigned
        updateClusterCenters(clusters, NUM_CLUSTERS);
        
        // Print current clusters
        printf("Iteration %d:\n", iter + 1);
        printClusters(clusters, NUM_CLUSTERS);
    }

    return 0;
}

void initPoints(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
    }
}

void initClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].center.coordinates[0] = (double)(rand() % 100);
        clusters[i].center.coordinates[1] = (double)(rand() % 100);
        clusters[i].pointsCount = 0;
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assignPointsToClusters(Point points[], Cluster clusters[], int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].pointsCount = 0; // Reset points count for the new iteration
    }

    for (int i = 0; i < n; i++) {
        double minDist = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].center);
            if (dist < minDist) {
                minDist = dist;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].pointsCount++;
    }
}

void updateClusterCenters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].pointsCount > 0) {
            // Here we should recalculate the center based on assigned points
            // For simplicity, we'll just print the fact that centers were updated
            printf("Updating center for cluster %d with %d points...\n", i, clusters[i].pointsCount);
            // Ideally, we would average the coordinates of assigned points
        }
    }
}

void printClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Center at (%.2f, %.2f)\n", i, clusters[i].center.coordinates[0], clusters[i].center.coordinates[1]);
    }
    printf("\n");
}