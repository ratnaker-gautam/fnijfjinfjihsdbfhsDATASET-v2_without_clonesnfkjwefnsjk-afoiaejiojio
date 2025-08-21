//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point points[MAX_POINTS];
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coords[0] = rand() % 100; // x-coordinate
        points[i].coords[1] = rand() % 100; // y-coordinate
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i % num_points]; // Initial centroids
        clusters[i].num_points = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(b.coords[0] - a.coords[0], 2) + pow(b.coords[1] - a.coords[1], 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = calculate_distance(points[i], clusters[0].centroid);
        int closest_cluster = 0;

        for (int j = 1; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        // Check if point already belongs to a different cluster
        if (clusters[closest_cluster].num_points < MAX_POINTS) {
            clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
            changes++;
        }
    }
    return changes;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points == 0) continue; // Avoid division by zero
        double sum_x = 0.0, sum_y = 0.0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coords[0];
            sum_y += clusters[i].points[j].coords[1];
        }
        clusters[i].centroid.coords[0] = sum_x / clusters[i].num_points;
        clusters[i].centroid.coords[1] = sum_y / clusters[i].num_points;
        clusters[i].num_points = 0; // Reset point count for next iteration
    }
}

void k_means_clustering(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    initialize_clusters(clusters, num_clusters, points, num_points);
    int changes;
    do {
        changes = assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);
    } while (changes > 0);
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) with points:\n",
               i+1, clusters[i].centroid.coords[0], clusters[i].centroid.coords[1]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("    Point (%.2f, %.2f)\n", clusters[i].points[j].coords[0], clusters[i].points[j].coords[1]);
        }
    }
}

int main() {
    int num_points = 20;
    int num_clusters = 3;

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    srand(time(NULL)); // Seed for random point initialization
    initialize_points(points, num_points);
    k_means_clustering(points, num_points, clusters, num_clusters);
    print_clusters(clusters, num_clusters);

    return 0;
}