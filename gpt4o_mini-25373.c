//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point points[MAX_POINTS];
} Cluster;

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.y - b.y) * (a.x - b.x) * (a.y - b.y));
}

void initialize_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Reset point count
    }
    
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = -1;
        double min_dist = __DBL_MAX__;
        
        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

void update_centroids(Cluster *clusters, int k) {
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

void kmeans(Point *points, int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);
    
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        assign_points_to_clusters(points, clusters, num_points, k);
        update_centroids(clusters, k);
        
        // Print cluster centroids
        printf("Iteration %d:\n", iter + 1);
        for (int i = 0; i < k; i++) {
            printf("Cluster %d Centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    int num_points = 20; // Let's create 20 random points
    Point points[MAX_POINTS];

    // Generate random points
    printf("Generating random points:\n");
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
    printf("\n");

    int k = 3; // Number of clusters
    printf("Starting K-means with %d clusters...\n", k);
    kmeans(points, num_points, k);
    
    return 0;
}