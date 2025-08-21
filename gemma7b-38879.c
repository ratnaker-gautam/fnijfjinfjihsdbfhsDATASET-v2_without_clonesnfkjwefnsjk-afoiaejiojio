//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define DIM_SIZE 2

typedef struct Point {
    double x;
    double y;
} Point;

int main() {
    Point points[MAX_POINTS];
    int numPoints = 0;

    // Generate some points
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 10;
        points[i].y = rand() % 10;
        numPoints++;
    }

    // Calculate distances between points
    for (int i = 0; i < numPoints; i++) {
        for (int j = 0; j < numPoints; j++) {
            if (i != j) {
                double distance = sqrt(pow(points[i].x - points[j].x, 2) + pow(points[i].y - points[j].y, 2));
                printf("Distance between points %d and %d is %f\n", i, j, distance);
            }
        }
    }

    // Group points into clusters
    int clusters[MAX_POINTS];
    int numClusters = 0;

    for (int i = 0; i < numPoints; i++) {
        int cluster = -1;
        for (int j = 0; j < numClusters; j++) {
            if (points[i].x - points[j].x <= 2 && points[i].y - points[j].y <= 2) {
                cluster = j;
                break;
            }
        }
        if (cluster == -1) {
            clusters[i] = numClusters++;
        } else {
            clusters[i] = cluster;
        }
    }

    // Print cluster memberships
    for (int i = 0; i < numPoints; i++) {
        printf("Point %d belongs to cluster %d\n", i, clusters[i]);
    }

    return 0;
}