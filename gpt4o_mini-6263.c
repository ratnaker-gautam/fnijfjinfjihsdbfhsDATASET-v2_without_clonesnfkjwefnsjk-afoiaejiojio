//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int pointCount;
    Point points[MAX_POINTS];
} Cluster;

void initializeClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = (rand() % 100);
        clusters[i].centroid.y = (rand() % 100);
        clusters[i].pointCount = 0;
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow((a.x - b.x), 2) + pow((a.y - b.y), 2));
}

int assignClusters(Point points[], Cluster clusters[], int numPoints, int k) {
    int changes = 0;
    for (int i = 0; i < numPoints; i++) {
        double minDistance = DBL_MAX;
        int clusterIndex = -1;
        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }
        if (clusters[clusterIndex].pointCount < MAX_POINTS) {
            clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = points[i];
            changes++;
        }
    }
    return changes;
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].pointCount == 0) continue;

        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].pointCount; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sumX / clusters[i].pointCount;
        clusters[i].centroid.y = sumY / clusters[i].pointCount;
        clusters[i].pointCount = 0;  // Reset count for next iteration
    }
}

void kMeansClustering(Point points[], int numPoints, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, k);

    int iterations = 0;
    while (1) {
        int changes = assignClusters(points, clusters, numPoints, k);
        updateCentroids(clusters, k);
        if (changes == 0 || iterations > 100) break;
        iterations++;
    }

    // Print final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid=(%.2f, %.2f) with %d points:\n", 
                i + 1, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].pointCount);
        for (int j = 0; j < clusters[i].pointCount; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    int numPoints, k;
    Point points[MAX_POINTS];

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &numPoints);
    if (numPoints <= 0 || numPoints > MAX_POINTS) {
        printf("Invalid number of points!\n");
        return 1;
    }

    printf("Enter the points (x y format):\n");
    for (int i = 0; i < numPoints; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k <= 0 || k > MAX_CLUSTERS) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    kMeansClustering(points, numPoints, k);

    return 0;
}