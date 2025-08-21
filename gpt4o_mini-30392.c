//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = calculate_distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
        changes++;
    }
    return changes;
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue;
        double new_x = 0.0;
        double new_y = 0.0;

        for (int j = 0; j < clusters[i].point_count; j++) {
            new_x += clusters[i].points[j].coordinates[0];
            new_y += clusters[i].points[j].coordinates[1];
        }
        clusters[i].centroid.coordinates[0] = new_x / clusters[i].point_count;
        clusters[i].centroid.coordinates[1] = new_y / clusters[i].point_count;
    }
}

void kmeans(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, num_points);
    
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int i = 0; i < k; i++) {
            clusters[i].point_count = 0; // Reset cluster point count
        }
        
        int changes = assign_points_to_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);
        
        if (changes < THRESHOLD) {
            break;
        }
    }

    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    Point points[MAX_POINTS];
    int num_points = 50; // Number of points to cluster
    int k = 3; // Number of desired clusters

    initialize_points(points, num_points);
    kmeans(points, num_points, k);

    return 0;
}