//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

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

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = (rand() % 100) / 10.0;  // Random x-coordinate
        clusters[i].centroid.y = (rand() % 100) / 10.0;  // Random y-coordinate
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = DBL_MAX;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points] = points[i];
        clusters[cluster_index].num_points++;
    }
}

void update_centroids(Cluster clusters[], int k) {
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

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points, k;

    printf("Enter the number of points (up to %d): ", MAX_POINTS);
    scanf("%d", &num_points);

    for (int i = 0; i < num_points; i++) {
        printf("Enter point %d (x, y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (up to %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    // Initialize clusters with random centroids
    initialize_clusters(clusters, k);

    int iterations = 10;
    for (int iteration = 0; iteration < iterations; iteration++) {
        // Clear the previous cluster points
        for (int i = 0; i < k; i++) {
            clusters[i].num_points = 0;
        }

        // Assign points to the nearest cluster
        assign_points_to_clusters(points, num_points, clusters, k);

        // Update the centroids based on assigned points
        update_centroids(clusters, k);

        printf("\nIteration %d:\n", iteration + 1);
        for (int i = 0; i < k; i++) {
            printf("Cluster %d - Centroid: (%.2f, %.2f) | Points: %d\n", i + 1,
                   clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].num_points);
        }
    }

    printf("\nFinal clusters after %d iterations:\n", iterations);
    for (int i = 0; i < k; i++) {
        printf("Cluster %d - Centroid: (%.2f, %.2f) | Points: %d\n", i + 1,
               clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].num_points);
    }

    return 0;
}