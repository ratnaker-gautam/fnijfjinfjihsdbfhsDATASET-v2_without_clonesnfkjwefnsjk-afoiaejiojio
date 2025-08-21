//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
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
    int pointCount;
} Cluster;

double euclideanDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initializeClusters(Cluster clusters[], int k, Point points[], int totalPoints) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % totalPoints];
        clusters[i].pointCount = 0;
    }
}

void assignPointsToClusters(Cluster clusters[], int k, Point points[], int totalPoints) {
    for (int i = 0; i < k; i++) {
        clusters[i].pointCount = 0;  // Reset point count
    }

    for (int i = 0; i < totalPoints; i++) {
        int bestCluster = 0;
        double minDistance = euclideanDistance(points[i], clusters[0].centroid);
        
        for (int j = 1; j < k; j++) {
            double distance = euclideanDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                bestCluster = j;
            }
        }

        clusters[bestCluster].points[clusters[bestCluster].pointCount++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].pointCount == 0) continue; // No points in cluster

        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].pointCount; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sumX / clusters[i].pointCount;
        clusters[i].centroid.y = sumY / clusters[i].pointCount;
    }
}

int main() {
    int totalPoints, k;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &totalPoints);

    if (totalPoints < 1 || totalPoints > MAX_POINTS) {
        printf("Invalid number of points!\n");
        return 1;
    }

    printf("Enter the points (x y format):\n");
    for (int i = 0; i < totalPoints; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (K, max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k < 1 || k > MAX_CLUSTERS) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    initializeClusters(clusters, k, points, totalPoints);

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        assignPointsToClusters(clusters, k, points, totalPoints);
        updateCentroids(clusters, k);
    }

    printf("Final clusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].pointCount; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
    
    return 0;
}