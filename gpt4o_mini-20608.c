//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2
#define THRESHOLD 0.01

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int pointCount;
    Point points[MAX_POINTS];
} Cluster;

void initializePoints(Point points[], int totalPoints) {
    for (int i = 0; i < totalPoints; i++) {
        points[i].coordinates[0] = rand() % 100; // X coordinate
        points[i].coordinates[1] = rand() % 100; // Y coordinate
    }
}

void displayPoints(Point points[], int totalPoints) {
    printf("Points:\n");
    for (int i = 0; i < totalPoints; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
}

void printCluster(Cluster cluster, int clusterIndex) {
    printf("Cluster %d:\n", clusterIndex);
    printf("Centroid: (%.2f, %.2f)\n", cluster.centroid.coordinates[0], cluster.centroid.coordinates[1]);
    for (int i = 0; i < cluster.pointCount; i++) {
        printf("    Point %d: (%.2f, %.2f)\n", i, cluster.points[i].coordinates[0], cluster.points[i].coordinates[1]);
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

int findClosestCluster(Point point, Cluster clusters[], int clusterCount) {
    double minDistance = calculateDistance(point, clusters[0].centroid);
    int closestCluster = 0;
    
    for (int i = 1; i < clusterCount; i++) {
        double distance = calculateDistance(point, clusters[i].centroid);
        if (distance < minDistance) {
            minDistance = distance;
            closestCluster = i;
        }
    }
    return closestCluster;
}

void updateCentroids(Cluster clusters[], int clusterCount) {
    for (int i = 0; i < clusterCount; i++) {
        if (clusters[i].pointCount > 0) {
            clusters[i].centroid.coordinates[0] = 0;
            clusters[i].centroid.coordinates[1] = 0;

            for (int j = 0; j < clusters[i].pointCount; j++) {
                clusters[i].centroid.coordinates[0] += clusters[i].points[j].coordinates[0];
                clusters[i].centroid.coordinates[1] += clusters[i].points[j].coordinates[1];
            }
            clusters[i].centroid.coordinates[0] /= clusters[i].pointCount;
            clusters[i].centroid.coordinates[1] /= clusters[i].pointCount;
        }
    }
}

int kMeans(Point points[], int totalPoints, Cluster clusters[], int clusterCount) {
    for (int i = 0; i < clusterCount; i++) {
        clusters[i].centroid.coordinates[0] = rand() % 100;
        clusters[i].centroid.coordinates[1] = rand() % 100;
        clusters[i].pointCount = 0;
    }

    int iterations = 0;
    int changed;
    do {
        changed = 0;

        for (int i = 0; i < clusterCount; i++) {
            clusters[i].pointCount = 0; // Reset point count
        }

        for (int i = 0; i < totalPoints; i++) {
            int clusterIndex = findClosestCluster(points[i], clusters, clusterCount);
            clusters[clusterIndex].points[clusters[clusterIndex].pointCount++] = points[i];
        }

        for (int i = 0; i < clusterCount; i++) {
            Point oldCentroid = clusters[i].centroid;
            updateCentroids(clusters, clusterCount);
            if (calculateDistance(oldCentroid, clusters[i].centroid) > THRESHOLD) {
                changed = 1; // Centroid changed
            }
        }
        iterations++;
    } while (changed);

    return iterations;
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int totalPoints = 30;
    int clusterCount = 3;
    initializePoints(points, totalPoints);
    
    printf("Initial Data:\n");
    displayPoints(points, totalPoints);
    
    int iterations = kMeans(points, totalPoints, clusters, clusterCount);

    printf("\nK-means Clustering Results after %d iterations:\n", iterations);
    for (int i = 0; i < clusterCount; i++) {
        printCluster(clusters[i], i);
    }

    return 0;
}