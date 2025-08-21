//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define K 3  // number of clusters

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int assignedPointsCount;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initializeClusters(Cluster clusters[K], Point points[], int pointCount) {
    srand(time(NULL));
    for (int i = 0; i < K; i++) {
        clusters[i].centroid = points[rand() % pointCount];
        clusters[i].assignedPointsCount = 0;
    }
}

void assignPointsToClusters(Point points[], int pointCount, Cluster clusters[K]) {
    for (int i = 0; i < K; i++) {
        clusters[i].assignedPointsCount = 0; // Reset count for new assignment
    }

    for (int i = 0; i < pointCount; i++) {
        double minDist = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < K; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < minDist) {
                minDist = dist;
                clusterIndex = j;
            }
        }
        
        clusters[clusterIndex].points[clusters[clusterIndex].assignedPointsCount++] = points[i];
    }
}

void updateCentroids(Cluster clusters[K]) {
    for (int i = 0; i < K; i++) {
        if (clusters[i].assignedPointsCount > 0) {
            double sumX = 0, sumY = 0;
            for (int j = 0; j < clusters[i].assignedPointsCount; j++) {
                sumX += clusters[i].points[j].x;
                sumY += clusters[i].points[j].y;
            }
            clusters[i].centroid.x = sumX / clusters[i].assignedPointsCount;
            clusters[i].centroid.y = sumY / clusters[i].assignedPointsCount;
        }
    }
}

int clustersChanged(Cluster clusters[K], Cluster oldClusters[K]) {
    for (int i = 0; i < K; i++) {
        if (clusters[i].centroid.x != oldClusters[i].centroid.x ||
            clusters[i].centroid.y != oldClusters[i].centroid.y) {
            return 1; // Clusters have changed
        }
    }
    return 0; // No change
}

void printClusters(Cluster clusters[K]) {
    for (int i = 0; i < K; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f), Points: \n", i + 1, 
                clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].assignedPointsCount; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[K];
    int pointCount = 0;

    // Randomly generating points for clustering
    srand(time(NULL));
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
        pointCount++;
    }

    initializeClusters(clusters, points, pointCount);
    
    Cluster oldClusters[K];

    do {
        // Store old cluster centroids for comparison
        for (int i = 0; i < K; i++) {
            oldClusters[i] = clusters[i];
        }

        assignPointsToClusters(points, pointCount, clusters);
        updateCentroids(clusters);
        
    } while (clustersChanged(clusters, oldClusters));

    printf("Final clusters:\n");
    printClusters(clusters);

    return 0;
}