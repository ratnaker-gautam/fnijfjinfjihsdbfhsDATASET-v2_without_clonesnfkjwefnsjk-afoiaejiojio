//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point dataPoints[MAX_DATA_POINTS];
    int pointCount;
} Cluster;

double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initializeClusters(Cluster clusters[], int k, Point data[], int dataSize) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = data[rand() % dataSize];
        clusters[i].pointCount = 0;
    }
}

void assignPointsToClusters(Cluster clusters[], int k, Point data[], int dataSize) {
    for (int i = 0; i < dataSize; i++) {
        double minDist = -1;
        int clusterIndex = 0;
        for (int j = 0; j < k; j++) {
            double dist = calculateDistance(data[i], clusters[j].centroid);
            if (minDist == -1 || dist < minDist) {
                minDist = dist;
                clusterIndex = j;
            }
        }
        clusters[clusterIndex].dataPoints[clusters[clusterIndex].pointCount] = data[i];
        clusters[clusterIndex].pointCount++;
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].pointCount > 0) {
            double sumX = 0, sumY = 0;
            for (int j = 0; j < clusters[i].pointCount; j++) {
                sumX += clusters[i].dataPoints[j].x;
                sumY += clusters[i].dataPoints[j].y;
            }
            clusters[i].centroid.x = sumX / clusters[i].pointCount;
            clusters[i].centroid.y = sumY / clusters[i].pointCount;
        }
        clusters[i].pointCount = 0; // Reset point count for next iteration
    }
}

bool hasConverged(Cluster oldClusters[], Cluster newClusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (oldClusters[i].centroid.x != newClusters[i].centroid.x || 
            oldClusters[i].centroid.y != newClusters[i].centroid.y) {
            return false;
        }
    }
    return true;
}

void printClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].pointCount; j++) {
            printf("   (%.2f, %.2f)\n", clusters[i].dataPoints[j].x, clusters[i].dataPoints[j].y);
        }
        printf("\n");
    }
}

int main() {
    int numDataPoints = 10;
    int k = 3;
    Point data[MAX_DATA_POINTS] = {
        {1.0, 1.0}, {1.5, 2.0}, {3.0, 3.0}, {5.0, 4.0}, 
        {3.5, 5.0}, {4.0, 2.0}, {8.0, 8.0}, {8.5, 9.0},
        {9.0, 7.0}, {7.0, 8.0}
    };

    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, k, data, numDataPoints);
    
    bool converged;
    Cluster oldClusters[MAX_CLUSTERS];

    do {
        // Copy current clusters to oldClusters
        for (int i = 0; i < k; i++) {
            oldClusters[i] = clusters[i];
        }

        // Assign points to the closest cluster
        assignPointsToClusters(clusters, k, data, numDataPoints);
        
        // Update centroids based on assigned points
        updateCentroids(clusters, k);

        // Check for convergence
        converged = hasConverged(oldClusters, clusters, k);
        
    } while (!converged);
    
    printClusters(clusters, k);

    return 0;
}