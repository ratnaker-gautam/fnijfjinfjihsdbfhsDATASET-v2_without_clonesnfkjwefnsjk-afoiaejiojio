//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint *points;
    int numberOfPoints;
} Cluster;

void initializeDataPoints(DataPoint *dataPoints, int n) {
    for (int i = 0; i < n; i++) {
        dataPoints[i].x = (double)(rand() % 100);
        dataPoints[i].y = (double)(rand() % 100);
    }
}

void initializeClusters(Cluster *clusters, DataPoint *dataPoints, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = dataPoints[i]; // Initialize centroid to first k data points
        clusters[i].points = (DataPoint *)malloc(MAX_DATA_POINTS * sizeof(DataPoint));
        clusters[i].numberOfPoints = 0;
    }
}

double calculateDistance(DataPoint a, DataPoint b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assignClusters(DataPoint *dataPoints, Cluster *clusters, int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].numberOfPoints = 0; // Reset points count
    }

    for (int i = 0; i < n; i++) {
        double minDistance = INFINITY;
        int assignedCluster = 0;
        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(dataPoints[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                assignedCluster = j;
            }
        }
        clusters[assignedCluster].points[clusters[assignedCluster].numberOfPoints++] = dataPoints[i];
    }
}

void updateCentroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].numberOfPoints; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        if (clusters[i].numberOfPoints > 0) {
            clusters[i].centroid.x = sumX / clusters[i].numberOfPoints;
            clusters[i].centroid.y = sumY / clusters[i].numberOfPoints;
        }
    }
}

int hasCentroidsChanged(Cluster *clusters, Cluster *previousClusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != previousClusters[i].centroid.x ||
            clusters[i].centroid.y != previousClusters[i].centroid.y) {
            return 1; // Centroids have changed
        }
    }
    return 0; // No change in centroids
}

void kMeansClustering(DataPoint *dataPoints, int n, int k) {
    Cluster *clusters = (Cluster *)malloc(k * sizeof(Cluster));
    Cluster *previousClusters = (Cluster *)malloc(k * sizeof(Cluster));

    // Initialize clusters
    initializeClusters(clusters, dataPoints, k);
    assignClusters(dataPoints, clusters, n, k);
    
    int iterations = 0;
    do {
        // Save current state of clusters
        for (int i = 0; i < k; i++) {
            previousClusters[i].centroid = clusters[i].centroid;
            previousClusters[i].numberOfPoints = clusters[i].numberOfPoints;
            for (int j = 0; j < clusters[i].numberOfPoints; j++) {
                previousClusters[i].points[j] = clusters[i].points[j];
            }
        }

        updateCentroids(clusters, k);
        assignClusters(dataPoints, clusters, n, k);
        
        iterations++;
    } while (hasCentroidsChanged(clusters, previousClusters, k) && iterations < 100);

    printf("K-means clustering completed in %d iterations.\n", iterations);
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f), Number of Points: %d\n", 
               i + 1, 
               clusters[i].centroid.x, 
               clusters[i].centroid.y, 
               clusters[i].numberOfPoints);
    }

    // Free allocated memory
    for (int i = 0; i < k; i++) {
        free(clusters[i].points);
    }
    free(clusters);
    free(previousClusters);
}

int main() {
    srand(time(0)); // Seed RNG
    DataPoint dataPoints[MAX_DATA_POINTS];
    int n = 50; // Number of data points
    int k = 3; // Number of clusters

    initializeDataPoints(dataPoints, n);
    kMeansClustering(dataPoints, n, k);

    return 0;
}