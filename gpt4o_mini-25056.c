//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

void initializeClusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = (rand() % 100);
        clusters[i].centroid.y = (rand() % 100);
        clusters[i].count = 0;
    }
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

int assignToClusters(Point points[], Cluster clusters[], int k, int n) {
    int changes = 0;
    for (int i = 0; i < n; i++) {
        double minDist = distance(points[i], clusters[0].centroid);
        int clusterIndex = 0;
        for (int j = 1; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < minDist) {
                minDist = dist;
                clusterIndex = j;
            }
        }
        if (clusters[clusterIndex].count < MAX_POINTS) {
            clusters[clusterIndex].points[clusters[clusterIndex].count] = points[i];
            clusters[clusterIndex].count++;
            changes++;
        }
    }
    return changes;
}

void updateCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sumX = 0, sumY = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sumX += clusters[i].points[j].x;
            sumY += clusters[i].points[j].y;
        }
        if (clusters[i].count > 0) {
            clusters[i].centroid.x = sumX / clusters[i].count;
            clusters[i].centroid.y = sumY / clusters[i].count;
        }
    }
}

void kMeansClustering(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, k);
    
    int iterations = 0;
    while (1) {
        for (int i = 0; i < k; i++) {
            clusters[i].count = 0; // Reset cluster counts
        }

        int changes = assignToClusters(points, clusters, k, n);
        if (changes == 0) {
            break; // No changes means convergence
        }
        updateCentroids(clusters, k);
        iterations++;
        printf("Iteration %d: Clusters updated\n", iterations);
    }

    // Output the final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    Point points[MAX_POINTS];
    int n;

    printf("Enter the number of points: ");
    scanf("%d", &n);

    if (n > MAX_POINTS) {
        printf("Maximum number of points is %d. Exiting...\n", MAX_POINTS);
        return 1;
    }

    // Generate random points
    for (int i = 0; i < n; i++) {
        points[i].x = (rand() % 100);
        points[i].y = (rand() % 100);
    }

    int k;
    printf("Enter the number of clusters: ");
    scanf("%d", &k);
    
    if (k > MAX_CLUSTERS) {
        printf("Maximum number of clusters is %d. Exiting...\n", MAX_CLUSTERS);
        return 1;
    }

    printf("\nRunning K-Means Clustering...\n");
    kMeansClustering(points, n, k);
    
    return 0;
}