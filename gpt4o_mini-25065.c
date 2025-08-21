//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_random_points(Point* points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100) / 10; // Random x in range [0, 10]
        points[i].coordinates[1] = (double)(rand() % 100) / 10; // Random y in range [0, 10]
    }
}

void initialize_clusters(Cluster* clusters, Point* points, int num_clusters, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i % num_points];
        clusters[i].point_count = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

int assign_points_to_clusters(Point* points, Cluster* clusters, int num_points, int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        if (clusters[closest_cluster].point_count < MAX_POINTS) {
            clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
        }
        changes++;
    }
    return changes;
}

void update_centroids(Cluster* clusters, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        if (clusters[j].point_count > 0) {
            double sum_x = 0;
            double sum_y = 0;

            for (int k = 0; k < clusters[j].point_count; k++) {
                sum_x += clusters[j].points[k].coordinates[0];
                sum_y += clusters[j].points[k].coordinates[1];
            }

            clusters[j].centroid.coordinates[0] = sum_x / clusters[j].point_count;
            clusters[j].centroid.coordinates[1] = sum_y / clusters[j].point_count;
        }
    }
}

void clear_clusters(Cluster* clusters, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].point_count = 0; // reset the point count for each cluster
    }
}

void print_clusters(Cluster* clusters, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        printf("Cluster %d:\n", j + 1);
        printf("  Centroid: (%.2f, %.2f)\n", clusters[j].centroid.coordinates[0], clusters[j].centroid.coordinates[1]);
        printf("  Points:\n");
        for (int k = 0; k < clusters[j].point_count; k++) {
            printf("    Point: (%.2f, %.2f)\n", clusters[j].points[k].coordinates[0], clusters[j].points[k].coordinates[1]);
        }
    }
}

int main() {
    srand(time(0));
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20; // Number of random points to create
    int num_clusters = 3; // Number of clusters
    int iteration = 0;

    initialize_random_points(points, num_points);
    initialize_clusters(clusters, points, num_clusters, num_points);

    while (iteration < MAX_ITERATIONS) {
        clear_clusters(clusters, num_clusters); // Clear previous points from clusters
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);

        printf("Iteration %d:\n", iteration + 1);
        print_clusters(clusters, num_clusters);
        iteration++;

        // Break condition: If centroids do not change significantly, we can break out of the loop.
        // However, for simplicity, we will not implement the convergence check here
    }

    return 0;
}