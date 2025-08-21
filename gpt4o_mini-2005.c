//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = (rand() % 100) + 1;
        clusters[i].centroid.y = (rand() % 100) + 1;
        clusters[i].count = 0;
    }
}

void assignClusters(Point points[], Cluster clusters[], int n, int k) {
    for (int i = 0; i < n; i++) {
        double minDistance = INFINITY;
        int clusterIndex = -1;
        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < minDistance) {
                minDistance = dist;
                clusterIndex = j;
            }
        }
        clusters[clusterIndex].points[clusters[clusterIndex].count++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].count == 0) continue;
        double sumX = 0;
        double sumY = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sumX / clusters[i].count;
        clusters[i].centroid.y = sumY / clusters[i].count;
    }
}

int clustersChanged(Cluster clusters[], Cluster oldClusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != oldClusters[i].centroid.x || 
            clusters[i].centroid.y != oldClusters[i].centroid.y) {
            return 1; // Changed
        }
    }
    return 0; // No Change
}

void clearClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0;
    }
}

void printClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%f, %f) Points:", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].count; j++) {
            printf(" (%f, %f)", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int n, k;

    printf("Enter number of points (max %d): ", MAX_POINTS);
    scanf("%d", &n);
    if (n > MAX_POINTS) n = MAX_POINTS;

    Point points[MAX_POINTS];
    for (int i = 0; i < n; i++) {
        points[i].x = (rand() % 100) + 1;
        points[i].y = (rand() % 100) + 1;
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k > MAX_CLUSTERS) k = MAX_CLUSTERS;

    Cluster clusters[MAX_CLUSTERS];
    initClusters(clusters, k);

    Cluster oldClusters[MAX_CLUSTERS];
    do {
        for (int i = 0; i < k; i++) {
            oldClusters[i] = clusters[i];
        }

        clearClusters(clusters, k);
        assignClusters(points, clusters, n, k);
        updateCentroids(clusters, k);

    } while (clustersChanged(clusters, oldClusters, k));

    printClusters(clusters, k);

    return 0;
}