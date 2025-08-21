//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Reset the number of points per cluster
    }

    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int assigned_cluster = -1;

        for (int j = 0; j < k; j++) {
            double dist = euclidean_distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                assigned_cluster = j;
            }
        }
        
        clusters[assigned_cluster].points[clusters[assigned_cluster].num_points++] = points[i];
    }
}

void calculate_new_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0;
        double sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
    }
}

int has_centroids_changed(Cluster clusters[], int k, Cluster previous_clusters[]) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != previous_clusters[i].centroid.x || 
            clusters[i].centroid.y != previous_clusters[i].centroid.y) {
            return 1; // Centroid has changed
        }
    }
    return 0; // No change
}

void k_means_clustering(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster previous_clusters[MAX_CLUSTERS];

    initialize_clusters(clusters, k, points, num_points);

    int iterations = 0;
    do {
        // Store the previous centroids
        for (int i = 0; i < k; i++) {
            previous_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(clusters, k, points, num_points);
        calculate_new_centroids(clusters, k);
        iterations++;
    } while (has_centroids_changed(clusters, k, previous_clusters) && iterations < 100);

    // Output results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0}, {8.0, 8.0},
        {1.0, 0.6}, {9.0, 11.0}, {8.0, 2.0}, {10.0, 2.0},
        {9.0, 3.0}
    };
    int num_points = 9;
    int k = 3; // Number of clusters

    srand(time(NULL)); // Seed the random number generator
    k_means_clustering(points, num_points, k);

    return 0;
}