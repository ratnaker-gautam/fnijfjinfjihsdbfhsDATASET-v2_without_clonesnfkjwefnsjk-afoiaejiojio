//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = (rand() % 100) / 10.0;  // Random x between 0 and 10
        clusters[i].centroid.y = (rand() % 100) / 10.0;  // Random y between 0 and 10
        clusters[i].point_count = 0;
    }
}

float calculate_distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int k) {
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        float min_distance = calculate_distance(points[i], clusters[0].centroid);
        
        // Find the closest cluster centroid
        for (int j = 1; j < k; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        // Assign point to closest cluster
        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue;  // Empty cluster guard

        float sum_x = 0;
        float sum_y = 0;

        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        clusters[i].centroid.x = sum_x / clusters[i].point_count;
        clusters[i].centroid.y = sum_y / clusters[i].point_count;
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20;   // Number of points to sample
    int k = 3;             // Number of clusters

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        points[i].x = (rand() % 100) / 10.0;  // Random x between 0 and 10
        points[i].y = (rand() % 100) / 10.0;  // Random y between 0 and 10
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].x, points[i].y);
    }

    // Initialize clusters
    initialize_clusters(clusters, k);

    int iterations = 10;
    for (int iteration = 0; iteration < iterations; iteration++) {
        printf("\nIteration %d\n", iteration + 1);
        
        // Reset cluster points
        for (int i = 0; i < k; i++) {
            clusters[i].point_count = 0;  // Clear previous assignments
        }

        // Assign points to the closest cluster
        assign_points_to_clusters(points, clusters, num_points, k);
        
        // Update the centroids of the clusters
        update_centroids(clusters, k);

        // Output the current cluster assignment
        for (int i = 0; i < k; i++) {
            printf("Cluster %d: Centroid (%.2f, %.2f) - Points: ", i, clusters[i].centroid.x, clusters[i].centroid.y);
            for (int j = 0; j < clusters[i].point_count; j++) {
                printf("(%.2f, %.2f) ", clusters[i].points[j].x, clusters[i].points[j].y);
            }
            printf("\n");
        }
    }

    return 0;
}