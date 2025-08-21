//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: innovative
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
    int assigned_points;
} Cluster;

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = ((float)rand() / RAND_MAX) * 100;
        clusters[i].centroid.y = ((float)rand() / RAND_MAX) * 100;
        clusters[i].assigned_points = 0;
    }
}

float calculate_distance(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int find_closest_cluster(Point p, Cluster clusters[], int k) {
    float min_distance = INFINITY;
    int closest_cluster = -1;
    
    for (int i = 0; i < k; i++) {
        float distance = calculate_distance(p, clusters[i].centroid);
        if (distance < min_distance) {
            min_distance = distance;
            closest_cluster = i;
        }
    }
    return closest_cluster;
}

void assign_points_to_clusters(Point points[], int total_points, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].assigned_points = 0; // Reset previous assignments
    }

    for (int i = 0; i < total_points; i++) {
        int closest_cluster = find_closest_cluster(points[i], clusters, k);
        clusters[closest_cluster].points[clusters[closest_cluster].assigned_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].assigned_points == 0) continue; // Avoid division by zero
        float sum_x = 0;
        float sum_y = 0;
        
        for (int j = 0; j < clusters[i].assigned_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        
        clusters[i].centroid.x = sum_x / clusters[i].assigned_points;
        clusters[i].centroid.y = sum_y / clusters[i].assigned_points;
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].assigned_points; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    Cluster clusters[K];
    const int total_points = 15;

    // Generate random points
    for (int i = 0; i < total_points; i++) {
        points[i].x = ((float)rand() / RAND_MAX) * 100;
        points[i].y = ((float)rand() / RAND_MAX) * 100;
    }

    initialize_clusters(clusters, K);

    int iterations = 10;
    for (int iter = 0; iter < iterations; iter++) {
        printf("Iteration %d\n", iter + 1);
        
        assign_points_to_clusters(points, total_points, clusters, K);
        update_centroids(clusters, K);
        print_clusters(clusters, K);
    }
    
    return 0;
}