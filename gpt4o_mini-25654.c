//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int numPoints;
} Cluster;

// Function declarations
void initPoints(Point points[], int numPoints);
double calculateDistance(Point p1, Point p2);
void clearClusters(Cluster clusters[], int numClusters);
void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int numClusters);
void calculateCentroids(Cluster clusters[], int numClusters);
int runKMeans(Point points[], int numPoints, int numClusters);

int main() {
    Point points[MAX_POINTS];
    int numPoints = 10;
    int numClusters = 3;

    initPoints(points, numPoints);

    printf("Initial Points:\n");
    for (int i = 0; i < numPoints; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }

    runKMeans(points, numPoints, numClusters);
    return 0;
}

void initPoints(Point points[], int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void clearClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].numPoints = 0;
    }
}

void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int numClusters) {
    for (int i = 0; i < numPoints; i++) {
        double minDistance = INFINITY;
        int clusterIndex = 0;

        for (int j = 0; j < numClusters; j++) {
            double distance = calculateDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].points[clusters[clusterIndex].numPoints] = points[i];
        clusters[clusterIndex].numPoints++;
    }
}

void calculateCentroids(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        double sumX = 0;
        double sumY = 0;

        for (int j = 0; j < clusters[i].numPoints; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }

        if (clusters[i].numPoints > 0) {
            clusters[i].centroid.x = sumX / clusters[i].numPoints;
            clusters[i].centroid.y = sumY / clusters[i].numPoints;
        }
    }
}

int runKMeans(Point points[], int numPoints, int numClusters) {
    Cluster clusters[MAX_CLUSTERS];

    // Initialize centroids
    for (int i = 0; i < numClusters; i++) {
        clusters[i].centroid = points[i]; // Randomly select first k points as centroids
    }

    int iterations = 0;
    while (iterations < 10) {
        clearClusters(clusters, numClusters);
        assignPointsToClusters(points, numPoints, clusters, numClusters);
        calculateCentroids(clusters, numClusters);

        printf("\nIteration %d:\n", iterations + 1);
        for (int i = 0; i < numClusters; i++) {
            printf("Cluster %d Centroid: (%.2f, %.2f) | Points: ", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
            for (int j = 0; j < clusters[i].numPoints; j++) {
                printf("[(%.2f, %.2f)] ", clusters[i].points[j].x, clusters[i].points[j].y);
            }
            printf("\n");
        }

        iterations++;
    }

    return 0;
}