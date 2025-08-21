//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 100
#define MAX_POINTS 1000
#define DIMENSIONS 3

typedef struct {
    double x, y, z;
} Point;

typedef struct {
    Point center;
    int count;
} Cluster;

Cluster clusters[MAX_CLUSTERS];
Point points[MAX_POINTS];
int numPoints = 0;
int numClusters = 0;

void initializeClusters() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].center.x = rand() % 100;
        clusters[i].center.y = rand() % 100;
        clusters[i].center.z = rand() % 100;
        clusters[i].count = 0;
    }
}

int findNearestCluster(Point point) {
    int nearestCluster = 0;
    double minDistance = 100000;
    for (int i = 0; i < numClusters; i++) {
        double distance = sqrt(pow(point.x - clusters[i].center.x, 2) +
                               pow(point.y - clusters[i].center.y, 2) +
                               pow(point.z - clusters[i].center.z, 2));
        if (distance < minDistance) {
            minDistance = distance;
            nearestCluster = i;
        }
    }
    return nearestCluster;
}

void addPointToCluster(int clusterIndex) {
    clusters[clusterIndex].count++;
}

void printClusters() {
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: ", i);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("(%d, %d, %d) ", points[i].x, points[i].y, points[i].z);
        }
        printf("\n");
    }
}

int main() {
    initializeClusters();
    srand(time(NULL));
    for (int i = 0; i < MAX_POINTS; i++) {
        Point point;
        point.x = rand() % 100;
        point.y = rand() % 100;
        point.z = rand() % 100;
        int nearestCluster = findNearestCluster(point);
        addPointToCluster(nearestCluster);
        points[i] = point;
        numPoints++;
    }
    printClusters();
    return 0;
}