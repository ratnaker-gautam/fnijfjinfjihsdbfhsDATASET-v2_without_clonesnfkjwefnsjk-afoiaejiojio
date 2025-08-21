//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int count;
    Point points[MAX_POINTS];
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void initializeClusters(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100; // Random x coordinate
        clusters[i].centroid.y = rand() % 100; // Random y coordinate
        clusters[i].count = 0;
    }
}

void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int k) {
    for (int i = 0; i < numPoints; i++) {
        double minDistance = distance(points[i], clusters[0].centroid);
        int clusterIndex = 0;
        
        for (int j = 1; j < k; j++) {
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
        if (clusters[i].count == 0) continue; // Avoid division by zero
        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sumX / clusters[i].count;
        clusters[i].centroid.y = sumY / clusters[i].count;
    }
}

int main() {
    int numPoints, k;
    Point points[MAX_POINTS];
    Cluster clusters[10];

    printf("Enter the number of points: ");
    scanf("%d", &numPoints);

    printf("Enter the points (x y format):\n");
    for (int i = 0; i < numPoints; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (k): ");
    scanf("%d", &k);

    if (k <= 0 || k > 10) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    initializeClusters(clusters, k);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Clear previous cluster points
        for (int i = 0; i < k; i++) {
            clusters[i].count = 0;
        }

        // Assign points to clusters
        assignPointsToClusters(points, numPoints, clusters, k);

        // Update cluster centroids
        updateCentroids(clusters, k);
    }

    printf("Final cluster centroids and their points:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}