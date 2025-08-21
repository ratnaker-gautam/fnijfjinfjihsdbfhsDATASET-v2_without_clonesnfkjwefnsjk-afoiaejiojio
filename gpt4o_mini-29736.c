//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
    Point points[MAX_POINTS];
} Cluster;

// Function Prototypes
void initializePoints(Point points[], int *numPoints);
void initializeClusters(Cluster clusters[], int numClusters);
void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int numClusters);
void updateCentroids(Cluster clusters[], int numClusters);
float calculateDistance(Point *a, Point *b);
void displayClusters(Cluster clusters[], int numClusters);
int isCentroidChanged(Cluster clusters[], int numClusters);

int main() {
    int numPoints, numClusters;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Get user input
    initializePoints(points, &numPoints);
    
    printf("Enter the number of clusters (1-%d): ", MAX_CLUSTERS);
    scanf("%d", &numClusters);
    if (numClusters > MAX_CLUSTERS || numClusters <= 0) {
        printf("Invalid number of clusters. Exiting.\n");
        exit(1);
    }

    initializeClusters(clusters, numClusters);

    do {
        assignPointsToClusters(points, numPoints, clusters, numClusters);
        updateCentroids(clusters, numClusters);
    } while (isCentroidChanged(clusters, numClusters));

    // Display the result
    displayClusters(clusters, numClusters);

    return 0;
}

void initializePoints(Point points[], int *numPoints) {
    printf("Enter the number of points (1-%d): ", MAX_POINTS);
    scanf("%d", numPoints);
    for (int i = 0; i < *numPoints; i++) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%f %f", &points[i].coordinates[0], &points[i].coordinates[1]);
    }
}

void initializeClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].size = 0;
        printf("Enter initial centroid for cluster %d (x y): ", i + 1);
        scanf("%f %f", &clusters[i].centroid.coordinates[0], &clusters[i].centroid.coordinates[1]);
    }
}

void assignPointsToClusters(Point points[], int numPoints, Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].size = 0; // Reset cluster size
    }

    for (int i = 0; i < numPoints; i++) {
        float minDistance = INFINITY;
        int clusterIndex = 0;

        for (int j = 0; j < numClusters; j++) {
            float distance = calculateDistance(&points[i], &clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].points[clusters[clusterIndex].size++] = points[i];
    }
}

void updateCentroids(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        if (clusters[i].size > 0) {
            clusters[i].centroid.coordinates[0] = 0;
            clusters[i].centroid.coordinates[1] = 0;

            for (int j = 0; j < clusters[i].size; j++) {
                clusters[i].centroid.coordinates[0] += clusters[i].points[j].coordinates[0];
                clusters[i].centroid.coordinates[1] += clusters[i].points[j].coordinates[1];
            }

            clusters[i].centroid.coordinates[0] /= clusters[i].size;
            clusters[i].centroid.coordinates[1] /= clusters[i].size;
        }
    }
}

float calculateDistance(Point *a, Point *b) {
    return sqrt(pow(a->coordinates[0] - b->coordinates[0], 2) + 
                pow(a->coordinates[1] - b->coordinates[1], 2));
}

void displayClusters(Cluster clusters[], int numClusters) {
    printf("\nResulting Clusters:\n");
    for (int i = 0; i < numClusters; i++) {
        printf("\nCluster %d (Centroid: %.2f, %.2f):\n", 
                i + 1, 
                clusters[i].centroid.coordinates[0], 
                clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].size; j++) {
            printf("  Point %d: (%.2f, %.2f)\n", j + 1, 
                   clusters[i].points[j].coordinates[0], 
                   clusters[i].points[j].coordinates[1]);
        }
    }
}

int isCentroidChanged(Cluster clusters[], int numClusters) {
    static float oldCentroids[MAX_CLUSTERS][DIMENSIONS] = {0};
    int changed = 0;

    for (int i = 0; i < numClusters; i++) {
        if (clusters[i].centroid.coordinates[0] != oldCentroids[i][0] || 
            clusters[i].centroid.coordinates[1] != oldCentroids[i][1]) {
            changed = 1;
            oldCentroids[i][0] = clusters[i].centroid.coordinates[0];
            oldCentroids[i][1] = clusters[i].centroid.coordinates[1];
        }
    }
    return changed;
}