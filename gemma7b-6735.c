//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 20

typedef struct point {
    int x;
    int y;
} point;

typedef struct cluster {
    point points[MAX_POINTS];
    int numPoints;
    int clusterId;
} cluster;

int main() {
    point points[MAX_POINTS];
    cluster clusters[MAX_CLUSTERS];
    int numClusters = 0;

    // Generate points
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Create clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].numPoints = 0;
        clusters[i].clusterId = i;
    }

    // Assign points to clusters
    for (int i = 0; i < MAX_POINTS; i++) {
        int clusterId = rand() % MAX_CLUSTERS;
        clusters[clusterId].points[clusters[clusterId].numPoints++] = points[i];
    }

    // Print clusters
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d:\n", clusters[i].clusterId);
        for (int j = 0; j < clusters[i].numPoints; j++) {
            printf("  (%d, %d)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}