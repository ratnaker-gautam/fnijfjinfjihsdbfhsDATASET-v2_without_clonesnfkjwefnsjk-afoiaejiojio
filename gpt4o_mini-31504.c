//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i % n]; // Choose initial centroids
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset points count for each cluster
    }

    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0;
        double sum_y = 0;

        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].point_count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].point_count;
            clusters[i].centroid.y = sum_y / clusters[i].point_count;
        }
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x 
            || old_clusters[i].centroid.y != new_clusters[i].centroid.y) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void kmeans(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];

    initialize_clusters(clusters, k, points, n);

    int iteration = 0;
    do {
        iteration++;
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Copy old clusters for convergence check
        }

        assign_points_to_clusters(clusters, k, points, n);
        update_centroids(clusters, k);

    } while (!has_converged(old_clusters, clusters, k));

    printf("K-Means converged in %d iterations.\n", iteration);
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points: ");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("(%.2f, %.2f) ", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0}, 
        {8.0, 8.0}, {1.0, 0.6}, {9.0, 11.0}
    };
    
    int num_points = 6;
    int num_clusters = 2;

    kmeans(points, num_points, num_clusters);

    return 0;
}