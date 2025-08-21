//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point points[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i];
        clusters[i].point_count = 0;
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int find_nearest_cluster(Point p, Cluster clusters[], int k) {
    double min_distance = distance(p, clusters[0].centroid);
    int nearest_cluster_index = 0;

    for (int i = 1; i < k; i++) {
        double dist = distance(p, clusters[i].centroid);
        if (dist < min_distance) {
            min_distance = dist;
            nearest_cluster_index = i;
        }
    }
    return nearest_cluster_index;
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0;  // Reset point count for each cluster
    }

    for (int i = 0; i < num_points; i++) {
        int cluster_index = find_nearest_cluster(points[i], clusters, k);
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].point_count;
        clusters[i].centroid.y = sum_y / clusters[i].point_count;
    }
}

int has_changed(Cluster clusters[], Cluster old_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != old_clusters[i].centroid.x ||
            clusters[i].centroid.y != old_clusters[i].centroid.y) {
            return 1; // Return true if there is a change
        }
    }
    return 0; // No change
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f), Points:\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    int num_points = 30;
    int k = 3;  // number of clusters

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, points, k);

    int iteration = 0;
    do {
        // Save old clusters before updating
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(points, num_points, clusters, k);
        update_clusters(clusters, k);

        printf("Iteration %d:\n", iteration);
        print_clusters(clusters, k);
        iteration++;
    } while (has_changed(clusters, old_clusters, k));

    return 0;
}