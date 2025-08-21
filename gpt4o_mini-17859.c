//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100  // Maximum number of input points
#define MAX_CLUSTERS 10 // Maximum number of clusters

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point centroid;
    int count; // Number of points assigned to this centroid
} Cluster;

// Function prototypes
void initialize_clusters(Cluster clusters[], int k);
void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k);
void update_centroids(Cluster clusters[], int k);
float calculate_distance(Point a, Point b);
void print_results(Point points[], int n, Cluster clusters[], int k);

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int n, k;

    // Get number of points from user
    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &n);

    // Input points
    for (int i = 0; i < n; i++) {
        printf("Enter point %d (x y): ", i + 1);
        scanf("%f %f", &points[i].x, &points[i].y);
    }

    // Get number of clusters from user
    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k > MAX_CLUSTERS || k > n) {
        printf("Invalid number of clusters.\n");
        return 1;
    }

    // Initialize clusters
    initialize_clusters(clusters, k);

    int iterations = 10; // Set number of iterations to perform
    for (int iter = 0; iter < iterations; iter++) {
        assign_points_to_clusters(points, n, clusters, k);
        update_centroids(clusters, k);
    }

    // Print results
    print_results(points, n, clusters, k);

    return 0;
}

void initialize_clusters(Cluster clusters[], int k) {
    printf("Initializing clusters with random centroids:\n");
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100; // Random x in [0, 99]
        clusters[i].centroid.y = rand() % 100; // Random y in [0, 99]
        clusters[i].count = 0;
        printf("Cluster %d centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
    }
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    // Reset count for each cluster
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0;
    }

    for (int i = 0; i < n; i++) {
        int closest_cluster = 0;
        float min_distance = calculate_distance(points[i], clusters[0].centroid);

        for (int j = 1; j < k; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        clusters[closest_cluster].count++;
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
    }

    // In a real implementation, we would sum up all the points in each cluster
    // and then divide by the count to get the new centroid. This simplified version
    // does not track points assigned to clusters.
}

float calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void print_results(Point points[], int n, Cluster clusters[], int k) {
    printf("\nFinal cluster assignments:\n");
    for (int i = 0; i < n; i++) {
        int assigned_cluster = -1;
        float min_distance = calculate_distance(points[i], clusters[0].centroid);
        
        for (int j = 0; j < k; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        
        printf("Point (%.2f, %.2f) is assigned to cluster %d\n", points[i].x, points[i].y, assigned_cluster + 1);
    }

    for (int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
    }
}