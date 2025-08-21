//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define CONVERGENCE_THRESHOLD 0.001
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint dataPoints[MAX_DATA_POINTS];
    int numPoints;
} Cluster;

void initializeClusters(Cluster clusters[], int k, DataPoint dataPoints[], int numPoints);
double calculateDistance(DataPoint a, DataPoint b);
void assignDataPointsToClusters(Cluster clusters[], int k, DataPoint dataPoints[], int numPoints);
void recalculateCentroids(Cluster clusters[], int k);
int hasConverged(Cluster clusters[], int k, double prevCentroids[][DIMENSIONS]);
void kMeansClustering(DataPoint dataPoints[], int numPoints, int k);

int main() {
    DataPoint dataPoints[MAX_DATA_POINTS];
    int numPoints, k, i;

    // Input number of data points
    printf("Enter the number of data points (max %d): ", MAX_DATA_POINTS);
    scanf("%d", &numPoints);

    // Input data points
    for (i = 0; i < numPoints; i++) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &dataPoints[i].coordinates[0], &dataPoints[i].coordinates[1]);
    }

    // Input number of clusters
    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    // Perform K-Means clustering
    kMeansClustering(dataPoints, numPoints, k);

    return 0;
}

void kMeansClustering(DataPoint dataPoints[], int numPoints, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, k, dataPoints, numPoints);
    
    double prevCentroids[MAX_CLUSTERS][DIMENSIONS];
    int iteration = 0;

    while (iteration < MAX_ITERATIONS) {
        assignDataPointsToClusters(clusters, k, dataPoints, numPoints);
        
        // Store current centroids for convergence checking
        for (int i = 0; i < k; i++) {
            prevCentroids[i][0] = clusters[i].centroid.coordinates[0];
            prevCentroids[i][1] = clusters[i].centroid.coordinates[1];
        }
        
        recalculateCentroids(clusters, k);
        
        // Check for convergence
        if (hasConverged(clusters, k, prevCentroids)) {
            printf("Converged after %d iterations.\n", iteration + 1);
            break;
        }
        iteration++;
    }

    // Output results
    printf("Clusters formation:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.3f, %.3f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].numPoints; j++) {
            printf("  Point %d: (%.3f, %.3f)\n", j + 1, clusters[i].dataPoints[j].coordinates[0], clusters[i].dataPoints[j].coordinates[1]);
        }
    }
}

void initializeClusters(Cluster clusters[], int k, DataPoint dataPoints[], int numPoints) {
    srand(time(NULL));
    for (int i = 0; i < k; i++) {
        int randomIndex = rand() % numPoints;
        clusters[i].centroid = dataPoints[randomIndex];
        clusters[i].numPoints = 0;
    }
}

double calculateDistance(DataPoint a, DataPoint b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assignDataPointsToClusters(Cluster clusters[], int k, DataPoint dataPoints[], int numPoints) {
    for (int i = 0; i < k; i++) {
        clusters[i].numPoints = 0; // Reset number of points in each cluster
    }

    for (int i = 0; i < numPoints; i++) {
        double minDistance = INFINITY;
        int minIndex = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(dataPoints[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                minIndex = j;
            }
        }

        clusters[minIndex].dataPoints[clusters[minIndex].numPoints++] = dataPoints[i];
    }
}

void recalculateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].numPoints == 0) continue;

        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].numPoints; j++) {
            sumX += clusters[i].dataPoints[j].coordinates[0];
            sumY += clusters[i].dataPoints[j].coordinates[1];
        }
        
        clusters[i].centroid.coordinates[0] = sumX / clusters[i].numPoints;
        clusters[i].centroid.coordinates[1] = sumY / clusters[i].numPoints;
    }
}

int hasConverged(Cluster clusters[], int k, double prevCentroids[][DIMENSIONS]) {
    for (int i = 0; i < k; i++) {
        double distance = calculateDistance(clusters[i].centroid, (DataPoint){ .coordinates = {prevCentroids[i][0], prevCentroids[i][1]} });
        if (distance > CONVERGENCE_THRESHOLD) {
            return 0; // Cluster has not converged
        }
    }
    return 1; // All clusters have converged
}