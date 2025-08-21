//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    float data[DIMENSIONS];
} DataPoint;

typedef struct {
    float centroid[DIMENSIONS];
    int count;
} Cluster;

DataPoint dataPoints[MAX_DATA_POINTS];
int numDataPoints = 0;
Cluster clusters[MAX_CLUSTERS];
int numClusters = 0;

// Function to calculate Euclidean distance
float euclideanDistance(DataPoint *p1, Cluster *cluster) {
    float distance = 0.0f;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(p1->data[i] - cluster->centroid[i], 2);
    }
    return sqrt(distance);
}

// Function to initialize clusters randomly
void initializeClusters() {
    for (int i = 0; i < numClusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = dataPoints[rand() % numDataPoints].data[j];
        }
        clusters[i].count = 0;
    }
}

// Function to assign data points to the closest cluster
void assignClusters() {
    for (int i = 0; i < numDataPoints; i++) {
        float minDistance = INFINITY;
        int minIndex = -1;
        for (int j = 0; j < numClusters; j++) {
            float distance = euclideanDistance(&dataPoints[i], &clusters[j]);
            if (distance < minDistance) {
                minDistance = distance;
                minIndex = j;
            }
        }
        // Assign data point to closest cluster (increment count)
        clusters[minIndex].count++;
    }
}

// Function to update cluster centroids
void updateCentroids() {
    for (int i = 0; i < numClusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = 0; // Reset centroid
        }

        for (int k = 0; k < numDataPoints; k++) {
            float distance = euclideanDistance(&dataPoints[k], &clusters[i]);
            if (distance < THRESHOLD) {
                for (int j = 0; j < DIMENSIONS; j++) {
                    clusters[i].centroid[j] += dataPoints[k].data[j];
                }
            }
        }

        if (clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[i].centroid[j] /= clusters[i].count;
            }
        }
        clusters[i].count = 0; // Reset count for next iteration
    }
}

// Function to perform K-means clustering
void kMeansClustering(int k) {
    numClusters = k;
    initializeClusters();
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        assignClusters();
        updateCentroids();
    }
}

// Function to print data points and clusters
void printResults() {
    printf("Data Points:\n");
    for (int i = 0; i < numDataPoints; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, dataPoints[i].data[0], dataPoints[i].data[1]);
    }
    
    printf("\nClusters:\n");
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: (Centroid: %.2f, %.2f)\n", i + 1, clusters[i].centroid[0], clusters[i].centroid[1]);
    }
}

int main() {
    // Generate random data points for demonstration
    srand(42); // Seed for reproducibility
    numDataPoints = 10; // Suppose we want to cluster 10 points
    for (int i = 0; i < numDataPoints; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            dataPoints[i].data[j] = (float)(rand() % 100); // Random points in range 0-99
        }
    }

    int k = 3; // Number of clusters
    kMeansClustering(k);
    printResults();
    
    return 0;
}