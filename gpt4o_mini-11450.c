//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
    Point points[MAX_POINTS];
} Cluster;

void initialize_points(Point points[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (float)(rand() % 100) / 10;  // Random points [0.0, 10.0)
        }
    }
}

float euclidean_distance(Point a, Point b) {
    float distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster clusters[], Point points[], int num_clusters, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i];  // Initial centroids as the first points
        clusters[i].size = 0;                // Reset sizes
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        float min_distance = euclidean_distance(points[i], clusters[0].centroid);
        
        for (int j = 1; j < num_clusters; j++) {
            float distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        clusters[closest_cluster].points[clusters[closest_cluster].size] = points[i];
        clusters[closest_cluster].size++;
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].size == 0) continue;  // Skip empty clusters
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = 0.0;  // Reset centroid
        }
        
        for (int j = 0; j < clusters[i].size; j++) {
            for (int k = 0; k < DIMENSIONS; k++) {
                clusters[i].centroid.coordinates[k] += clusters[i].points[j].coordinates[k];
            }
        }
        
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] /= clusters[i].size;  // Average
        }
    }
}

void clear_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].size = 0;  // Reset cluster size
    }
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid at (%.2f, %.2f) contains:\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].size; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    int num_points = 50;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, points, num_clusters, num_points);
    
    int iterations = 10; // Number of iterations
    for (int iter = 0; iter < iterations; iter++) {
        clear_clusters(clusters, num_clusters);
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);
    }

    print_clusters(clusters, num_clusters);
    
    return 0;
}