//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int id;
    Point points[MAX_POINTS];
    int pointsCount;
} Cluster;

void initializePoints(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
    }
}

double euclideanDistance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void initializeClusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % n];
        clusters[i].id = i;
        clusters[i].pointsCount = 0;
    }
}

void assignPointsToClusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < n; i++) {
        double minDistance = -1;
        int clusterId = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclideanDistance(points[i], clusters[j].centroid);
            if (minDistance == -1 || distance < minDistance) {
                minDistance = distance;
                clusterId = j;
            }
        }
        clusters[clusterId].points[clusters[clusterId].pointsCount++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double xSum = 0, ySum = 0;
        for (int j = 0; j < clusters[i].pointsCount; j++) {
            xSum += clusters[i].points[j].coordinates[0];
            ySum += clusters[i].points[j].coordinates[1];
        }
        if (clusters[i].pointsCount > 0) {
            clusters[i].centroid.coordinates[0] = xSum / clusters[i].pointsCount;
            clusters[i].centroid.coordinates[1] = ySum / clusters[i].pointsCount;
        }
        clusters[i].pointsCount = 0; // Reset for the next iteration
    }
}

int main() {
    srand(time(0)); // Seed for randomness
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int numPoints = 20, numClusters = 3;

    initializePoints(points, numPoints);
    initializeClusters(clusters, numClusters, points, numPoints);

    for (int iteration = 0; iteration < 10; iteration++) {
        assignPointsToClusters(points, numPoints, clusters, numClusters);
        updateCentroids(clusters, numClusters);
    }

    printf("Final clusters:\n");
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d (Centroid: (%.2f, %.2f)):\n", clusters[i].id, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].pointsCount; j++) {
            printf("\tPoint (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }

    return 0;
}