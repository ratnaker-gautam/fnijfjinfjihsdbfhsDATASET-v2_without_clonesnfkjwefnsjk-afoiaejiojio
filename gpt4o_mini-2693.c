//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    int count;
    Point points[MAX_POINTS];
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (double) rand() / RAND_MAX * 100; // Random points in the range [0, 100]
        }
    }
}

double calculate_distance(Point p1, Point p2) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(p1.coordinates[i] - p2.coordinates[i], 2);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster clusters[], Point points[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i]; // Choose first few points as initial centroids
        clusters[i].count = 0;
    }
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }

        // If point already has an assigned cluster, ignore changes
        if (clusters[assigned_cluster].count < MAX_POINTS) {
            clusters[assigned_cluster].points[clusters[assigned_cluster].count++] = points[i];
        }
    }

    return changes; // Return how many points were assigned
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                double sum = 0.0;
                for (int k = 0; k < clusters[i].count; k++) {
                    sum += clusters[i].points[k].coordinates[j];
                }
                clusters[i].centroid.coordinates[j] = sum / clusters[i].count;
            }
        }
    }
}

void print_results(Cluster clusters[], int num_clusters) {
    printf("Cluster centers and their points:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d centroid: ( ", i + 1);
        for (int j = 0; j < DIMENSIONS; j++)
            printf("%lf ", clusters[i].centroid.coordinates[j]);
        printf(")\n");

        printf("Points: ");
        for (int k = 0; k < clusters[i].count; k++) {
            printf("( ");
            for (int j = 0; j < DIMENSIONS; j++)
                printf("%lf ", clusters[i].points[k].coordinates[j]);
            printf(") ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int num_points = 30;           // Total points
    int num_clusters = 3;          // Desired clusters
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, points, num_clusters);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Clear previous cluster points
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].count = 0;
        }

        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);
    }

    print_results(clusters, num_clusters);

    return 0;
}