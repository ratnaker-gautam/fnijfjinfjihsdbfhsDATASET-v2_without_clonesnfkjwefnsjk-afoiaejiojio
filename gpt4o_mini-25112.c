//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint dataPoints[MAX_DATA_POINTS];
    int numPoints;
} Cluster;

double calculateDistance(DataPoint a, DataPoint b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int findNearestCluster(DataPoint point, Cluster clusters[], int k) {
    double minDistance = calculateDistance(point, clusters[0].centroid);
    int nearestCluster = 0;

    for (int i = 1; i < k; i++) {
        double distance = calculateDistance(point, clusters[i].centroid);
        if (distance < minDistance) {
            minDistance = distance;
            nearestCluster = i;
        }
    }
    return nearestCluster;
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].numPoints == 0) continue;
        
        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].numPoints; j++) {
            sumX += clusters[i].dataPoints[j].x;
            sumY += clusters[i].dataPoints[j].y;
        }
        
        clusters[i].centroid.x = sumX / clusters[i].numPoints;
        clusters[i].centroid.y = sumY / clusters[i].numPoints;
    }
}

int main() {
    int k, n;
    DataPoint data[MAX_DATA_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int iterations = 10;

    printf("Enter the number of data points (max %d): ", MAX_DATA_POINTS);
    scanf("%d", &n);
    
    printf("Enter the data points (x y):\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &data[i].x, &data[i].y);
    }
    
    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    // Initialize random centroids
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = data[rand() % n];
        clusters[i].numPoints = 0;
    }

    for (int itr = 0; itr < iterations; itr++) {
        // Clear clusters
        for (int i = 0; i < k; i++) {
            clusters[i].numPoints = 0;
        }

        // Assign data points to the nearest cluster
        for (int i = 0; i < n; i++) {
            int nearestCluster = findNearestCluster(data[i], clusters, k);
            clusters[nearestCluster].dataPoints[clusters[nearestCluster].numPoints++] = data[i];
        }

        // Update centroids
        updateCentroids(clusters, k);
    }

    // Output the clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f), Points: ", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].numPoints; j++) {
            printf("(%.2f, %.2f) ", clusters[i].dataPoints[j].x, clusters[i].dataPoints[j].y);
        }
        printf("\n");
    }

    return 0;
}