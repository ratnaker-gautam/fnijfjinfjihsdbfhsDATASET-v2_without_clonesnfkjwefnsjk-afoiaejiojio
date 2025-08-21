//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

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

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0;
        clusters[i].centroid.x = rand() % 100; // Random x coordinate
        clusters[i].centroid.y = rand() % 100; // Random y coordinate
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < point_count; i++) {
        double min_distance = INT_MAX;
        int closest_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue;

        double sum_x = 0;
        double sum_y = 0;
        
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        
        clusters[i].centroid.x = sum_x / clusters[i].point_count;
        clusters[i].centroid.y = sum_y / clusters[i].point_count;
    }
}

int are_centroids_equal(Cluster clusters[], Cluster old_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != old_clusters[i].centroid.x ||
            clusters[i].centroid.y != old_clusters[i].centroid.y) {
            return 0; // Centroids are not equal
        }
    }
    return 1; // Centroids are equal
}

void k_means_clustering(Point points[], int point_count, Cluster clusters[], int k, int max_iterations) {
    initialize_clusters(clusters, k);
    Cluster old_clusters[MAX_CLUSTERS];

    for (int iter = 0; iter < max_iterations; iter++) {
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Store the old centroids
        }
        
        assign_points_to_clusters(points, point_count, clusters, k);
        update_centroids(clusters, k);
        
        if (are_centroids_equal(clusters, old_clusters, k)) {
            printf("Centroids stabilized after %d iterations.\n", iter);
            break; // Centroids have stabilized; exit the loop
        }
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int point_count, k, max_iterations;

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &point_count);

    printf("Enter the coordinates of %d points (x y):\n", point_count);
    for (int i = 0; i < point_count; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    printf("Enter the maximum number of iterations: ");
    scanf("%d", &max_iterations);

    k_means_clustering(points, point_count, clusters, k, max_iterations);
    print_clusters(clusters, k);

    return 0;
}