//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int count;
    Point points[MAX_POINTS];
} Cluster;

double euclidean_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(sum);
}

void initialize_points(Point points[], int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = rand() % 100; // Random values between 0 and 99
        }
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int point_count) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % point_count]; // Randomly select initial centroids
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int k) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;
        
        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int n = 0; n < clusters[i].count; n++) {
                sum += clusters[i].points[n].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].count;
        }
        clusters[i].count = 0; // Reset for next iteration
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int k = 3; // Number of clusters

    initialize_points(points, MAX_POINTS);
    initialize_clusters(clusters, k, points, MAX_POINTS);
    
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(points, MAX_POINTS, clusters, k);
        update_centroids(clusters, k);
    }

    printf("Cluster results:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (", i + 1);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) {
                printf(", ");
            }
        }
        printf(") - Containing %d points\n", clusters[i].count);
    }
    
    return 0;
}