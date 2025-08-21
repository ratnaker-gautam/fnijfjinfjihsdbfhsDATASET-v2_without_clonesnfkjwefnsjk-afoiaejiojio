//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint center;
    DataPoint points[MAX_DATA_POINTS];
    int pointCount;
} Cluster;

void initializeDataPoints(DataPoint *dataPoints, int numPoints) {
    srand(time(NULL));
    for (int i = 0; i < numPoints; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            dataPoints[i].coordinates[j] = (rand() % 100) / 10.0; // Random float between 0 and 10
        }
    }
}

void initializeClusters(Cluster *clusters, int numClusters, DataPoint *dataPoints, int numDataPoints) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].center = dataPoints[rand() % numDataPoints]; // Random center from data points
        clusters[i].pointCount = 0;
    }
}

double calculateDistance(DataPoint a, DataPoint b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

int assignToNearestCluster(DataPoint point, Cluster *clusters, int numClusters) {
    int nearestClusterIndex = 0;
    double minDistance = calculateDistance(point, clusters[0].center);
    
    for (int i = 1; i < numClusters; i++) {
        double distance = calculateDistance(point, clusters[i].center);
        if (distance < minDistance) {
            minDistance = distance;
            nearestClusterIndex = i;
        }
    }
    return nearestClusterIndex;
}

void clearClusterPoints(Cluster *clusters, int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].pointCount = 0;
    }
}

void updateClusterCenters(Cluster *clusters, int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        if (clusters[i].pointCount == 0) continue;

        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].pointCount; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].center.coordinates[j] = sum / clusters[i].pointCount;
        }
    }
}

void printClusters(Cluster *clusters, int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d Center: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%.2f", clusters[i].center.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf("), Points: %d\n", clusters[i].pointCount);
    }
}

int main() {
    DataPoint dataPoints[MAX_DATA_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int numPoints = 20;
    int numClusters = 3;

    initializeDataPoints(dataPoints, numPoints);
    initializeClusters(clusters, numClusters, dataPoints, numPoints);

    int iterations = 10;
    for (int it = 0; it < iterations; it++) {
        clearClusterPoints(clusters, numClusters);
        for (int i = 0; i < numPoints; i++) {
            int clusterIndex = assignToNearestCluster(dataPoints[i], clusters, numClusters);
            clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = dataPoints[i];
        }
        updateClusterCenters(clusters, numClusters);
        printf("Iteration %d:\n", it + 1);
        printClusters(clusters, numClusters);
    }

    return 0;
}