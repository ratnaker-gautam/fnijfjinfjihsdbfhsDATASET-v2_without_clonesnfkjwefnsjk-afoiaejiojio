//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point points[MAX_POINTS];
} Cluster;

double euclidean_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.coordinates[0] = (double)(rand() % 100); // Random x
        clusters[i].centroid.coordinates[1] = (double)(rand() % 100); // Random y
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].num_points;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].num_points;
        }
    }
}

int main() {
    srand(time(NULL));
    
    int num_points = 50;
    Point points[MAX_POINTS];

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100); // Random x
        points[i].coordinates[1] = (double)(rand() % 100); // Random y
    }

    int k = 3; // Number of clusters
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int i = 0; i < k; i++) {
            clusters[i].num_points = 0; // Reset point count
        }

        assign_points_to_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);
    }

    // Output results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f) | Points: %d\n", 
                i + 1, 
                clusters[i].centroid.coordinates[0], 
                clusters[i].centroid.coordinates[1], 
                clusters[i].num_points);
    }

    return 0;
}