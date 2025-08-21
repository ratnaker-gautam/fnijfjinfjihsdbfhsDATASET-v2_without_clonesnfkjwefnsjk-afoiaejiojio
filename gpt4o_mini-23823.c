//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define EPSILON 0.001

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initClusters(Cluster clusters[], Point points[], int numClusters, int numPoints) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].centroid = points[i];  // First numClusters points are initial centroids
        clusters[i].count = 0;
    }
}

void assignPointsToClusters(Cluster clusters[], Point points[], int numClusters, int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        double minDist = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < numClusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < minDist) {
                minDist = dist;
                clusterIndex = j;
            }
        }
        
        // Assign the point to the closest cluster
        clusters[clusterIndex].points[clusters[clusterIndex].count++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        double sumX = 0, sumY = 0;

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

int hasConverged(Cluster oldClusters[], Cluster newClusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        if (distance(oldClusters[i].centroid, newClusters[i].centroid) > EPSILON) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void printClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    int numPoints, numClusters;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    printf("Enter number of points: ");
    scanf("%d", &numPoints);
    
    if (numPoints > MAX_POINTS) {
        fprintf(stderr, "Exceeds maximum points limit.\n");
        return 1;
    }

    printf("Enter the points (x y):\n");
    for (int i = 0; i < numPoints; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter number of clusters: ");
    scanf("%d", &numClusters);

    if (numClusters > MAX_CLUSTERS) {
        fprintf(stderr, "Exceeds maximum clusters limit.\n");
        return 1;
    }

    initClusters(clusters, points, numClusters, numPoints);
    Cluster oldClusters[MAX_CLUSTERS];

    int iterations = 0;
    do {
        // Store old centroids
        for (int i = 0; i < numClusters; i++) {
            oldClusters[i] = clusters[i];
            clusters[i].count = 0; // Reset point count
        }
        
        assignPointsToClusters(clusters, points, numClusters, numPoints);
        updateCentroids(clusters, numClusters);
        
        iterations++;
    } while (!hasConverged(oldClusters, clusters, numClusters) && iterations < 100);

    printClusters(clusters, numClusters);
    return 0;
}