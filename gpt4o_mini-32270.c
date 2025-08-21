//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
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
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double calculate_distance(Point a, Point b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].point_count = 0;
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = (rand() % 100) / 10.0; // Random centroid
        }
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count == 0) {
            continue; // No points in this cluster
        }

        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].point_count; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].point_count;
        }
    }
}

void k_means(Point points[], int point_count, int cluster_count) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, cluster_count);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Reset clusters
        for (int i = 0; i < cluster_count; i++) {
            clusters[i].point_count = 0;
        }

        // Assign points to nearest cluster
        assign_points_to_clusters(points, point_count, clusters, cluster_count);
        // Update centroids
        update_centroids(clusters, cluster_count);
    }

    // Output final clusters and centroids
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d Centroid: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(") \nPoints: \n");

        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (");
            for (int k = 0; k < DIMENSIONS; k++) {
                printf("%lf", clusters[i].points[j].coordinates[k]);
                if (k < DIMENSIONS - 1) printf(", ");
            }
            printf(")\n");
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    int point_count = 10;

    // Randomly generate points
    for (int i = 0; i < point_count; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (rand() % 100) / 10.0; // Random point
        }
    }

    int cluster_count = 3; // Number of clusters
    k_means(points, point_count, cluster_count);

    return 0;
}