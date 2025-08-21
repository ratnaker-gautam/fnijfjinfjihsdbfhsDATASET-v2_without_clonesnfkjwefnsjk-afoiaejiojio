//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point data[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data[i].coordinates[j] = rand() % 100;  // Random points in a 0-99 range
        }
    }
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.coordinates[0] = rand() % 100;
        clusters[i].centroid.coordinates[1] = rand() % 100;
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

void assign_points_to_clusters(Point data[], Cluster clusters[], int num_points, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0;  // Reset point count for each iteration
    }

    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double min_distance = calculate_distance(data[i], clusters[0].centroid);
        for (int j = 1; j < k; j++) {
            double distance = calculate_distance(data[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = data[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue;  // Avoid division by zero
        
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int l = 0; l < clusters[i].point_count; l++) {
                sum += clusters[i].points[l].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].point_count;
        }
    }
}

void k_means_clustering(Point data[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    
    initialize_clusters(clusters, k);
    
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(data, clusters, num_points, k);
        update_centroids(clusters, k);
    }

    // Print resulting clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) Points:\n", 
               i + 1, 
               clusters[i].centroid.coordinates[0], 
               clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], 
                   clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    int num_points = 50;  // Generating 50 random points
    int k = 3;            // Number of clusters
    
    Point data[MAX_POINTS];
    initialize_points(data, num_points);
    k_means_clustering(data, num_points, k);
    
    return 0;
}