//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: immersive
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
    int num_points;
} Cluster;

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i]; // choose first 'k' points as initial centroids
        clusters[i].num_points = 0;
    }
}

int assign_points_to_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    int changed = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        // Assign point to the cluster
        if (cluster_index != -1) {
            clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
            changed = 1; // If any point was assigned to a different cluster
        }
    }
    return changed;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points > 0) {
            double sum_x = 0, sum_y = 0;
            for (int j = 0; j < clusters[i].num_points; j++) {
                sum_x += clusters[i].points[j].x;
                sum_y += clusters[i].points[j].y;
            }
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
        clusters[i].num_points = 0; // Reset for next iteration
    }
}

void k_means_clustering(Point points[], int num_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters, points, num_points);

    int iteration = 0;
    int changed;
    do {
        printf("Iteration %d\n", iteration);
        changed = assign_points_to_clusters(clusters, num_clusters, points, num_points);
        update_centroids(clusters, num_clusters);
        iteration++;
    } while (changed);

    // Print final clusters
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0}, {8.0, 8.0},
        {1.0, 0.6}, {9.0, 11.0}, {8.0, 2.0}, {10.0, 2.0},
        {9.0, 3.0}, {7.0, 5.0}, {2.0, 5.0}, {6.0, 1.0}
    };
    int num_points = 12;
    int num_clusters = 3;

    k_means_clustering(points, num_points, num_clusters);
    return 0;
}