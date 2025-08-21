//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 200
#define MAX_CLUSTERS 5
#define MAX_ITERATIONS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

// Function prototype
void generateRandomPoints(Point points[], int num_points);
void initializeClusters(Cluster clusters[], Point points[], int k, int num_points);
double euclideanDistance(Point a, Point b);
void assignPointsToClusters(Point points[], Cluster clusters[], int num_points, int k);
void updateClusterCentroids(Cluster clusters[], int k);
void kMeans(Point points[], int num_points, int k);
void printClusters(Cluster clusters[], int k);

int main() {
    srand(time(NULL)); // Seed for randomness
    int num_points = 100; // Total number of points
    int k = 3; // Number of clusters
    Point points[MAX_POINTS];

    // Generate random points
    generateRandomPoints(points, num_points);
    
    // Start k-means clustering
    kMeans(points, num_points, k);

    return 0;
}

void generateRandomPoints(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = (double)(rand() % 100); // Random x coordinate
        points[i].y = (double)(rand() % 100); // Random y coordinate
    }
}

void initializeClusters(Cluster clusters[], Point points[], int k, int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points]; // Randomly select initial centroids
        clusters[i].count = 0; // Reset point count
    }
}

double euclideanDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assignPointsToClusters(Point points[], Cluster clusters[], int num_points, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0; // Reset cluster point count
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclideanDistance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].count++] = points[i]; // Add the point to the cluster
    }
}

void updateClusterCentroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].count;
            clusters[i].centroid.y = sum_y / clusters[i].count;
        }
    }
}

void kMeans(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initializeClusters(clusters, points, k, num_points);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Assign points to clusters
        assignPointsToClusters(points, clusters, num_points, k);
        // Update cluster centroids
        updateClusterCentroids(clusters, k);
    }

    // Print the final clusters
    printClusters(clusters, k);
}

void printClusters(Cluster clusters[], int k) {
    printf("Clusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d (Centroid: (%.2f, %.2f))\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  Point %d: (%.2f, %.2f)\n", j + 1, clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}