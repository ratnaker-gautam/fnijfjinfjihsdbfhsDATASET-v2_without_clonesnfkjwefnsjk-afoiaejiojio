//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int pointCount;
} Cluster;

void initPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void assignPointsToClusters(Point points[], Cluster clusters[], int count, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].pointCount = 0; // Reset point count in each cluster
    }

    for (int i = 0; i < count; i++) {
        double minDistance = -1;
        int clusterIndex = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (minDistance == -1 || distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        // Assign point to the closest cluster
        clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sumX = 0;
        double sumY = 0;

        for (int j = 0; j < clusters[i].pointCount; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }

        if (clusters[i].pointCount > 0) {
            clusters[i].centroid.x = sumX / clusters[i].pointCount;
            clusters[i].centroid.y = sumY / clusters[i].pointCount;
        }
    }
}

int main() {
    srand(time(NULL));

    int n = 50; // Number of data points
    int k = 5;  // Number of clusters

    Point points[MAX_POINTS];
    initPoints(points, n);

    Cluster clusters[MAX_CLUSTERS];

    // Initialize cluster centroids randomly from the data points
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % n];
    }
    
    int iterations = 10;
    for (int iter = 0; iter < iterations; iter++) {
        assignPointsToClusters(points, clusters, n, k);
        updateCentroids(clusters, k);

        printf("Iteration %d:\n", iter + 1);
        for (int i = 0; i < k; i++) {
            printf("Cluster %d: Centroid (%.2f, %.2f) | Points: ", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
            for (int j = 0; j < clusters[i].pointCount; j++) {
                printf("(%0.1f, %0.1f) ", clusters[i].points[j].x, clusters[i].points[j].y);
            }
            printf("\n");
        }
        printf("----------------------------------------------------\n");
    }

    return 0;
}