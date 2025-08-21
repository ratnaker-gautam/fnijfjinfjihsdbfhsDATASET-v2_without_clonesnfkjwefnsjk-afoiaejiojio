//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int assignedPoints;
} Cluster;

double distance(Point a, Point b) {
    double sum = 0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void initializeClusters(Cluster clusters[], int k, Point points[], int numPoints) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % numPoints];
        clusters[i].assignedPoints = 0;
    }
}

void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int k) {
    for (int i = 0; i < numPoints; i++) {
        double minDistance = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < minDistance) {
                minDistance = dist;
                clusterIndex = j;
            }
        }
        
        clusters[clusterIndex].points[clusters[clusterIndex].assignedPoints] = points[i];
        clusters[clusterIndex].assignedPoints++;
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].assignedPoints == 0) continue;

        double sum[DIMENSIONS] = {0};
        for (int j = 0; j < clusters[i].assignedPoints; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                sum[d] += clusters[i].points[j].coordinates[d];
            }
        }
        
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[i].centroid.coordinates[d] = sum[d] / clusters[i].assignedPoints;
        }
    }
}

void clearClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].assignedPoints = 0;
    }
}

void printClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (", i);
        for (int d = 0; d < DIMENSIONS; d++) {
            printf("%f", clusters[i].centroid.coordinates[d]);
            if (d < DIMENSIONS - 1) {
                printf(", ");
            }
        }
        printf(") [Points: %d]\n", clusters[i].assignedPoints);
    }
}

int main() {
    srand(time(NULL));
    
    int numPoints = 30;
    Point points[numPoints];

    // Generating random points
    for (int i = 0; i < numPoints; i++) {
        points[i].coordinates[0] = (double)(rand() % 100) / 100 * 100;
        points[i].coordinates[1] = (double)(rand() % 100) / 100 * 100;
    }

    int k = 3;  // number of clusters
    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, k, points, numPoints);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assignPointsToClusters(points, numPoints, clusters, k);
        updateCentroids(clusters, k);
        clearClusters(clusters, k);
    }
    
    printClusters(clusters, k);
    
    return 0;
}