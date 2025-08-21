//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5

typedef struct {
    float x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

void initialize_points(Point *points, int n) {
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100; // Random x coordinate
        points[i].y = rand() % 100; // Random y coordinate
    }
}

void initialize_clusters(Cluster *clusters, int k, Point *points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % MAX_POINTS];
        clusters[i].count = 0;
    }
}

float calculate_distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0; // Reset count
    }

    for (int i = 0; i < n; i++) {
        float min_distance = INFINITY;
        int closest_cluster = 0;
        
        for (int j = 0; j < k; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].count++] = points[i];
    }
}

void update_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        float sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].count;
            clusters[i].centroid.y = sum_y / clusters[i].count;
        }
    }
}

int has_converged(Cluster *clusters, Cluster *old_clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].centroid.x != old_clusters[i].centroid.x ||
            clusters[i].centroid.y != old_clusters[i].centroid.y) {
            return 0; // Not yet converged
        }
    }
    return 1; // Converged
}

void print_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points in Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("Point(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int num_points = 20; // We will generate 20 points
    int num_clusters = 3; // We are clustering them into 3 clusters
    
    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points);

    int iterations = 0;
    while (1) {
        iterations++;
        Cluster old_clusters[MAX_CLUSTERS];
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i]; // Copy current centroids
            clusters[i].count = 0; // Reset points in clusters
        }

        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);

        if (has_converged(clusters, old_clusters, num_clusters)) {
            printf("Clustering has converged after %d iterations!\n", iterations);
            break;
        }
    }

    print_clusters(clusters, num_clusters);

    return 0;
}