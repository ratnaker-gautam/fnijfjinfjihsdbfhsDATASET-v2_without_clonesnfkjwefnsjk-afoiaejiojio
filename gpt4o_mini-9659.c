//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_ITERATIONS 100
#define DIMENSIONS 2
#define K 3 // Number of clusters

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int pointsCount;
} Cluster;

// Function to initialize random points
void initializePoints(Point points[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = (float)(rand() % 100);
        points[i].coordinates[1] = (float)(rand() % 100);
    }
}

// Function to calculate the Euclidean distance between two points
float euclideanDistance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

// Function to initialize clusters
void initializeClusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i];
        clusters[i].pointsCount = 0;
    }
}

// Function to assign points to the nearest cluster
void assignPointsToClusters(Point points[], Cluster clusters[], int n) {
    for (int i = 0; i < n; i++) {
        float minDistance = INFINITY;
        int clusterIndex = -1;

        for (int j = 0; j < K; j++) {
            float distance = euclideanDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }
        
        clusters[clusterIndex].points[clusters[clusterIndex].pointsCount++] = points[i];
    }
}

// Function to update the centroids of the clusters
void updateCentroids(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        float sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].pointsCount; j++) {
            sumX += clusters[i].points[j].coordinates[0];
            sumY += clusters[i].points[j].coordinates[1];
        }
        
        if (clusters[i].pointsCount > 0) {
            clusters[i].centroid.coordinates[0] = sumX / clusters[i].pointsCount;
            clusters[i].centroid.coordinates[1] = sumY / clusters[i].pointsCount;
        }
    }
}

// Function to perform K-Means clustering
void kMeansClustering(Point points[], int n) {
    Cluster clusters[K];
    initializeClusters(clusters, points, K);

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        // Reset points in each cluster
        for (int j = 0; j < K; j++) {
            clusters[j].pointsCount = 0;
        }

        assignPointsToClusters(points, clusters, n);
        updateCentroids(clusters);
    }

    // Display the clusters
    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].pointsCount; j++) {
            printf("  Point(%0.2f, %0.2f)\n", 
                   clusters[i].points[j].coordinates[0], 
                   clusters[i].points[j].coordinates[1]);
        }
        printf("  Centroid(%0.2f, %0.2f)\n\n", 
               clusters[i].centroid.coordinates[0], 
               clusters[i].centroid.coordinates[1]);
    }
}

int main() {
    Point points[MAX_POINTS];

    // Initialize random points
    initializePoints(points, MAX_POINTS);
    
    // Perform K-Means Clustering
    kMeansClustering(points, MAX_POINTS);

    return 0;
}