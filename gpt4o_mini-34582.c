//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double data[DIMENSIONS];
    int clusterId;
} DataPoint;

typedef struct {
    double centroid[DIMENSIONS];
    int numPoints;
} Cluster;

void initDataPoints(DataPoint dataPoints[], int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        dataPoints[i].data[0] = (double)(rand() % 100); // x coordinate
        dataPoints[i].data[1] = (double)(rand() % 100); // y coordinate
        dataPoints[i].clusterId = -1; // Unassigned
    }
}

void initClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].centroid[0] = (double)(rand() % 100);
        clusters[i].centroid[1] = (double)(rand() % 100);
        clusters[i].numPoints = 0;
    }
}

double distance(double a[], double b[]) {
    return sqrt(pow(a[0] - b[0], 2) + pow(a[1] - b[1], 2));
}

void assignClusters(DataPoint dataPoints[], Cluster clusters[], int numPoints, int numClusters) {
    for (int i = 0; i < numPoints; i++) {
        double minDist = INFINITY;
        int clusterId = -1;
        
        for (int j = 0; j < numClusters; j++) {
            double dist = distance(dataPoints[i].data, clusters[j].centroid);
            if (dist < minDist) {
                minDist = dist;
                clusterId = j;
            }
        }
        dataPoints[i].clusterId = clusterId;
        clusters[clusterId].numPoints++;
    }
}

void updateCentroids(DataPoint dataPoints[], Cluster clusters[], int numPoints, int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].centroid[0] = 0.0;
        clusters[i].centroid[1] = 0.0;
        clusters[i].numPoints = 0;
    }
    
    for (int i = 0; i < numPoints; i++) {
        int clusterId = dataPoints[i].clusterId;
        clusters[clusterId].centroid[0] += dataPoints[i].data[0];
        clusters[clusterId].centroid[1] += dataPoints[i].data[1];
        clusters[clusterId].numPoints++;
    }
    
    for (int i = 0; i < numClusters; i++) {
        if (clusters[i].numPoints > 0) {
            clusters[i].centroid[0] /= clusters[i].numPoints;
            clusters[i].centroid[1] /= clusters[i].numPoints;
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    int numPoints = 50;
    int numClusters = 3;
    DataPoint dataPoints[MAX_DATA_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initDataPoints(dataPoints, numPoints);
    initClusters(clusters, numClusters);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        assignClusters(dataPoints, clusters, numPoints, numClusters);
        updateCentroids(dataPoints, clusters, numPoints, numClusters);
    }

    printf("Final Cluster Centers:\n");
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: (%.2f, %.2f)\n", i, clusters[i].centroid[0], clusters[i].centroid[1]);
    }

    printf("\nData Points and their Cluster Assignments:\n");
    for (int i = 0; i < numPoints; i++) {
        printf("Point (%.2f, %.2f) assigned to Cluster %d\n", dataPoints[i].data[0], dataPoints[i].data[1], dataPoints[i].clusterId);
    }

    return 0;
}