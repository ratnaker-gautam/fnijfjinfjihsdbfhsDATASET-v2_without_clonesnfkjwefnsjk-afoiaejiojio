//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (rand() % 100) / 10.0;  // Random x-coordinate
        points[i].coordinates[1] = (rand() % 100) / 10.0;  // Random y-coordinate
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.coordinates[0] = (rand() % 100) / 10.0;  // Random x-coordinate
        clusters[i].centroid.coordinates[1] = (rand() % 100) / 10.0;  // Random y-coordinate
        clusters[i].num_points = 0;  // Initialize number of points in cluster to 0
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    // Clear previous assignments
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = __DBL_MAX__;
        int assigned_cluster = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        
        clusters[assigned_cluster].points[clusters[assigned_cluster].num_points] = points[i];
        clusters[assigned_cluster].num_points++;
    }
}

void update_cluster_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.coordinates[0] = 0;
            clusters[i].centroid.coordinates[1] = 0;

            for (int j = 0; j < clusters[i].num_points; j++) {
                clusters[i].centroid.coordinates[0] += clusters[i].points[j].coordinates[0];
                clusters[i].centroid.coordinates[1] += clusters[i].points[j].coordinates[1];
            }
            clusters[i].centroid.coordinates[0] /= clusters[i].num_points;
            clusters[i].centroid.coordinates[1] /= clusters[i].num_points;
        }
    }
}

int main() {
    int num_points = 30;
    int num_clusters = 5;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    srand((unsigned)time(NULL));

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters);

    int iterations = 10;
    for (int it = 0; it < iterations; it++) {
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_cluster_centroids(clusters, num_clusters);
    }

    // Print the results
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d Centroid: (%f, %f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points in this cluster:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  Point %d: (%f, %f)\n", j + 1, clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }

    return 0;
}