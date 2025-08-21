//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define CLUSTER_COUNT 3
#define MAX_ITERATIONS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int points_count;
} Cluster;

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid.x = rand() % 100; // Random x coordinate
        clusters[i].centroid.y = rand() % 100; // Random y coordinate
        clusters[i].points_count = 0; // No points assigned initially
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        // Assign point to closest cluster
        clusters[cluster_index].points[clusters[cluster_index].points_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < clusters[i].points_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].points_count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].points_count;
            clusters[i].centroid.y = sum_y / clusters[i].points_count;
        }
    }
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    Cluster clusters[CLUSTER_COUNT];
    int point_count = MAX_POINTS;

    // Generate random points
    for (int i = 0; i < point_count; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    initialize_clusters(clusters, CLUSTER_COUNT);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Reset points count in clusters
        for (int i = 0; i < CLUSTER_COUNT; i++) {
            clusters[i].points_count = 0;
        }

        // Assign points to nearest clusters
        assign_points_to_clusters(points, point_count, clusters, CLUSTER_COUNT);
        
        // Update centroids of clusters
        update_centroids(clusters, CLUSTER_COUNT);
    }

    // Print the results
    for (int i = 0; i < CLUSTER_COUNT; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        
        for (int j = 0; j < clusters[i].points_count; j++) {
            printf("Point %d: (%.2f, %.2f)\n", j + 1, clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}