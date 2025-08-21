//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

void initializeClusters(Cluster clusters[], int k, int numPoints, Point points[]) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % numPoints];
        clusters[i].count = 0;
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assignPointsToClusters(Cluster clusters[], int k, Point points[], int numPoints) {
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0; // Reset count for each iteration
    }

    for (int i = 0; i < numPoints; i++) {
        double minDistance = INFINITY;
        int clusterIndex = 0;

        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].points[clusters[clusterIndex].count++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sumX = 0.0;
        double sumY = 0.0;

        for (int j = 0; j < clusters[i].count; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }

        if (clusters[i].count > 0) {
            clusters[i].centroid.x = sumX / clusters[i].count;
            clusters[i].centroid.y = sumY / clusters[i].count;
        }
    }
}

void printClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f), Points: ", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("(%.2f, %.2f) ", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    int numPoints = 50;
    int numClusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Generate random points
    srand(12345);
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    initializeClusters(clusters, numClusters, numPoints, points);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        assignPointsToClusters(clusters, numClusters, points, numPoints);
        updateCentroids(clusters, numClusters);
    }

    printClusters(clusters, numClusters);

    return 0;
}