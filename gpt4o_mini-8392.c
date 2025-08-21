//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

typedef struct {
    float x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

float distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void initializeClusters(Cluster clusters[], int numClusters, Point points[], int numPoints) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].centroid = points[rand() % numPoints];
        clusters[i].count = 0;
    }
}

void assignPointsToClusters(Cluster clusters[], int numClusters, Point points[], int numPoints) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].count = 0; // Reset cluster count for the iteration
    }

    for (int i = 0; i < numPoints; i++) {
        float minDistance = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < numClusters; j++) {
            float dist = distance(points[i], clusters[j].centroid);
            if (dist < minDistance) {
                minDistance = dist;
                clusterIndex = j;
            }
        }
        clusters[clusterIndex].points[clusters[clusterIndex].count] = points[i];
        clusters[clusterIndex].count++;
    }
}

void updateCentroids(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        float sumX = 0, sumY = 0;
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

void printClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f) contains points:\n", i, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    int numPoints, numClusters;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    srand(time(NULL));

    printf("Enter the number of points to generate (max %d): ", MAX_POINTS);
    scanf("%d", &numPoints);
    
    if (numPoints > MAX_POINTS) {
        printf("Number of points exceeds the maximum limit.\n");
        return 1;
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &numClusters);

    if (numClusters > MAX_CLUSTERS) {
        printf("Number of clusters exceeds the maximum limit.\n");
        return 1;
    }

    // Generate random points
    for (int i = 0; i < numPoints; i++) {
        points[i].x = (float)(rand() % 100);
        points[i].y = (float)(rand() % 100);
    }

    initializeClusters(clusters, numClusters, points, numPoints);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assignPointsToClusters(clusters, numClusters, points, numPoints);
        updateCentroids(clusters, numClusters);
    }

    printClusters(clusters, numClusters);
    
    return 0;
}