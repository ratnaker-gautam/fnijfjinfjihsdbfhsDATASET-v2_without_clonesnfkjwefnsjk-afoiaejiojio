//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int num_points;
} Cluster;

void initializePoints(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
        points[i].cluster = -1; // Initialize with no cluster assigned
    }
}

void initializeClusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid[0] = (double)(rand() % 100); 
        clusters[i].centroid[1] = (double)(rand() % 100); 
        clusters[i].num_points = 0; // Initialize with zero points
    }
}

double calculateDistance(Point *p1, Cluster *c) {
    return sqrt(pow(p1->coordinates[0] - c->centroid[0], 2) + 
                pow(p1->coordinates[1] - c->centroid[1], 2));
}

void assignClusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculateDistance(&points[i], &clusters[j]);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        points[i].cluster = cluster_index;
        clusters[cluster_index].num_points++;
    }
}

void updateCentroids(Point *points, Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0;
        double sum_y = 0;
        clusters[i].num_points = 0; // Reset for next iteration

        for (int j = 0; j < MAX_POINTS; j++) {
            if (points[j].cluster == i) {
                sum_x += points[j].coordinates[0];
                sum_y += points[j].coordinates[1];
                clusters[i].num_points++;
            }
        }
        if (clusters[i].num_points > 0) {
            clusters[i].centroid[0] = sum_x / clusters[i].num_points;
            clusters[i].centroid[1] = sum_y / clusters[i].num_points;
        }
    }
}

void kMeansClustering(Point *points, Cluster *clusters, int num_points, int num_clusters, int max_iterations) {
    for (int iter = 0; iter < max_iterations; iter++) {
        assignClusters(points, clusters, num_points, num_clusters);
        updateCentroids(points, clusters, num_clusters);
    }
}

void printResults(Point *points, int num_points, Cluster *clusters, int num_clusters) {
    printf("Clustered Points:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d - Centroid: (%.2f, %.2f)\n", i, clusters[i].centroid[0], clusters[i].centroid[1]);
        printf("Points in Cluster %d:\n", i);
        for (int j = 0; j < num_points; j++) {
            if (points[j].cluster == i) {
                printf("  (%.2f, %.2f)\n", points[j].coordinates[0], points[j].coordinates[1]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 10; // Number of data points
    int num_clusters = 3; // Number of clusters
    int max_iterations = 100; // Number of iterations for algorithm

    initializePoints(points, num_points);
    initializeClusters(clusters, num_clusters);
    
    printf("Initial Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
    printf("\n");

    kMeansClustering(points, clusters, num_points, num_clusters, max_iterations);
    printResults(points, num_points, clusters, num_clusters);

    return 0;
}