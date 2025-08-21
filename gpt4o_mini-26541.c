//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

double euclidean_distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].count = 0;
    }
}

void assign_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);
        int cluster_index = 0;
        
        for (int j = 1; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0;
        double sum_y = 0; 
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

int main() {
    srand(time(NULL));
    int n = 50;  // Number of data points
    int k = 3;   // Number of clusters
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Generating random points
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Step 1: Initialize clusters
    initialize_clusters(clusters, k);

    // Step 2: K-Means algorithm
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        for (int i = 0; i < k; i++) {
            clusters[i].count = 0; // Reset cluster point counts
        }

        assign_clusters(points, n, clusters, k);
        update_centroids(clusters, k);
    }

    // Step 3: Output results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points in Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}