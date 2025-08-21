//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: relaxed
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

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100; // random x in [0, 100)
        clusters[i].centroid.y = rand() % 100; // random y in [0, 100)
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    int changed = 0;

    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double dist = calculate_distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }

        // If the point is assigned to a new cluster, then it has changed
        if (clusters[cluster_index].point_count != 0) {
            changed = 1;
        }
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }

    return changed;
}

void calculate_new_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue;
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].point_count;
        clusters[i].centroid.y = sum_y / clusters[i].point_count;
    }
}

void print_clusters(Cluster clusters[], int k) {
    printf("\nClusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS] = {
        {1, 2}, {1, 4}, {1, 0},
        {10, 2}, {10, 4}, {10, 0},
        {5, 5}, {5, 4}, {5, 7}
    };
    
    int num_points = 9;
    int k = 3; // Number of clusters

    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);

    int iterations = 0;
    int changed;

    do {
        for (int i = 0; i < k; i++) {
            clusters[i].point_count = 0; // Clear points from last iteration
        }

        changed = assign_points_to_clusters(points, num_points, clusters, k);
        calculate_new_centroids(clusters, k);
        iterations++;
    } while (changed);

    print_clusters(clusters, k);
    return 0;
}