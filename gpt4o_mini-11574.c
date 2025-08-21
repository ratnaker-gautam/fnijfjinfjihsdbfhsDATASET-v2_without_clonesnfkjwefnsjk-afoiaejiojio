//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define K 3 // Number of clusters

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function to generate random points
void generate_random_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].x = (float)(rand() % 100);
        points[i].y = (float)(rand() % 100);
    }
}

// Function to calculate distance between two points
float calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to initialize clusters with random centroids
void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % MAX_POINTS];
        clusters[i].point_count = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Cluster clusters[], Point points[], int n) {
    for (int i = 0; i < n; i++) {
        float min_distance = calculate_distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < K; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

// Function to update centroids of the clusters
void update_centroids(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        float sum_x = 0.0, sum_y = 0.0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].point_count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].point_count;
            clusters[i].centroid.y = sum_y / clusters[i].point_count;
        }
        clusters[i].point_count = 0; // Reset count for next iteration
    }
}

// Main function
int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    generate_random_points(points, MAX_POINTS);

    Cluster clusters[K];
    initialize_clusters(clusters, points, K);

    int iterations = 0;
    const int max_iterations = 100;

    // K-Means Clustering Algorithm
    while (iterations < max_iterations) {
        assign_points_to_clusters(clusters, points, MAX_POINTS);
        update_centroids(clusters);
        iterations++;
    }

    // Print clusters and their centroids
    for (int i = 0; i < K; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points in Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf(" (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}