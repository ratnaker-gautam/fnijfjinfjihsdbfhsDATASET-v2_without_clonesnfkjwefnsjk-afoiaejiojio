//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_ITERATIONS 100
#define K 3 // Number of clusters

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int pointCount;
} Cluster;

// Function to calculate Euclidean distance
double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to initialize clusters with random centroids
void initializeClusters(Cluster clusters[], Point points[], int numPoints) {
    for (int i = 0; i < K; i++) {
        clusters[i].centroid = points[rand() % numPoints];
        clusters[i].pointCount = 0;
    }
}

// Function to assign points to the nearest cluster
void assignPointsToClusters(Cluster clusters[], Point points[], int numPoints) {
    for (int i = 0; i < K; i++) {
        clusters[i].pointCount = 0; // Reset point count
    }

    for (int i = 0; i < numPoints; i++) {
        double minDistance = calculateDistance(points[i], clusters[0].centroid);
        int clusterIndex = 0;

        for (int j = 1; j < K; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }
        clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = points[i];
    }
}

// Function to update cluster centroids
void updateCentroids(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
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

// Function to check if centroids have changed
int hasCentroidsChanged(Cluster oldClusters[], Cluster newClusters[]) {
    for (int i = 0; i < K; i++) {
        if (oldClusters[i].centroid.x != newClusters[i].centroid.x ||
            oldClusters[i].centroid.y != newClusters[i].centroid.y) {
            return 1; // Centroids have changed
        }
    }
    return 0; // No change in centroids
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Point points[MAX_POINTS];
    Cluster clusters[K];
    int numPoints = 100;

    // Generate random points
    for (int i = 0; i < numPoints; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }

    // Initialize clusters with random centroids
    initializeClusters(clusters, points, numPoints);

    Cluster oldClusters[K];
    int iterations = 0;

    // K-Means algorithm
    do {
        // Store old centroids
        for (int i = 0; i < K; i++) {
            oldClusters[i].centroid = clusters[i].centroid;
        }

        // Assign points to clusters
        assignPointsToClusters(clusters, points, numPoints);

        // Update centroids
        updateCentroids(clusters);

        iterations++;
    } while (iterations < MAX_ITERATIONS && hasCentroidsChanged(oldClusters, clusters));

    // Output results
    printf("K-Means Clustering Results:\n");
    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].pointCount; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}