//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CLUSTERS 5
#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_clusters(Cluster clusters[], int k, Point points[], int point_count);
double calculate_distance(Point a, Point b);
void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int point_count);
void calculate_centroids(Cluster clusters[], int k);
int clusters_changed(Cluster old_clusters[], Cluster new_clusters[], int k);
void k_means_clustering(Point points[], int point_count, int k);

int main() {
    srand(time(NULL));

    int k = 3;  // Number of clusters
    Point points[MAX_POINTS];

    // Generate random points
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].coords[0] = rand() % 100;  // Random x-coordinate
        points[i].coords[1] = rand() % 100;  // Random y-coordinate
    }

    k_means_clustering(points, MAX_POINTS, k);

    return 0;
}

void k_means_clustering(Point points[], int point_count, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, point_count);

    Cluster prev_clusters[MAX_CLUSTERS];
    int iterations = 0;

    do {
        for (int i = 0; i < k; i++) {
            prev_clusters[i] = clusters[i];  // Store previous clusters
            clusters[i].point_count = 0;      // Reset point count
        }

        assign_points_to_clusters(clusters, k, points, point_count);
        calculate_centroids(clusters, k);
        iterations++;
    } while (iterations < MAX_ITERATIONS && clusters_changed(prev_clusters, clusters, k));

    // Output cluster results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coords[0], clusters[i].centroid.coords[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n",
                   clusters[i].points[j].coords[0], clusters[i].points[j].coords[1]);
        }
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int point_count) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % point_count];  // Randomly choose a point as centroid
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coords[0] - b.coords[0], 2) + pow(a.coords[1] - b.coords[1], 2));
}

void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int point_count) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = calculate_distance(points[i], clusters[0].centroid);
        int nearest_cluster = 0;

        for (int j = 1; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                nearest_cluster = j;
            }
        }

        clusters[nearest_cluster].points[clusters[nearest_cluster].point_count++] = points[i];
    }
}

void calculate_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].coords[0];
            sum_y += clusters[i].points[j].coords[1];
        }
        if (clusters[i].point_count > 0) {
            clusters[i].centroid.coords[0] = sum_x / clusters[i].point_count;
            clusters[i].centroid.coords[1] = sum_y / clusters[i].point_count;
        }
    }
}

int clusters_changed(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (calculate_distance(old_clusters[i].centroid, new_clusters[i].centroid) > THRESHOLD) {
            return 1;
        }
    }
    return 0;
}