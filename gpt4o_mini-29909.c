//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x, y;
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint points[MAX_DATA_POINTS];
    int pointCount;
} Cluster;

void initializeClusters(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100; // Random x in [0, 100)
        clusters[i].centroid.y = rand() % 100; // Random y in [0, 100)
        clusters[i].pointCount = 0;
    }
}

double calculateDistance(DataPoint p1, DataPoint p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int assignCluster(DataPoint dataPoint, Cluster clusters[], int k) {
    int closestCluster = 0;
    double minDistance = calculateDistance(dataPoint, clusters[0].centroid);
    
    for(int i = 1; i < k; i++) {
        double distance = calculateDistance(dataPoint, clusters[i].centroid);
        if(distance < minDistance) {
            closestCluster = i;
            minDistance = distance;
        }
    }
    return closestCluster;
}

void updateCentroids(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        if(clusters[i].pointCount == 0) continue;
        
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        
        for(int j = 0; j < clusters[i].pointCount; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x;
            clusters[i].centroid.y += clusters[i].points[j].y;
        }
        
        clusters[i].centroid.x /= clusters[i].pointCount;
        clusters[i].centroid.y /= clusters[i].pointCount;
        
        clusters[i].pointCount = 0; // reset for next iteration
    }
}

void kMeans(DataPoint dataPoints[], int totalPoints, int k, Cluster clusters[]) {
    initializeClusters(clusters, k);
    int iterations = 0;

    do {
        for(int i = 0; i < totalPoints; i++) {
            int clusterIndex = assignCluster(dataPoints[i], clusters, k);
            clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = dataPoints[i];
        }
        
        updateCentroids(clusters, k);
        iterations++;
    } while(iterations < 100); // arbitrary limit for iterations
}

int main() {
    DataPoint dataPoints[MAX_DATA_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    
    int totalPoints = 10; // For demonstration, fill with 10 random points
    srand(time(NULL));
    
    for(int i = 0; i < totalPoints; i++) {
        dataPoints[i].x = rand() % 100; // Random x in [0, 100)
        dataPoints[i].y = rand() % 100; // Random y in [0, 100)
    }
    
    int k = 3; // let's say we want 3 clusters
    kMeans(dataPoints, totalPoints, k, clusters);
    
    for(int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (%.2f, %.2f)\n", i, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points in Cluster %d: \n", i);
        for(int j = 0; j < clusters[i].pointCount; j++) {
            printf("  Point: (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
    
    return 0;
}