//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int count;
} Cluster;

void initialize_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].coordinates[0] = (rand() % 100) / 100.0 * 100; // Random x in range 0-100
        points[i].coordinates[1] = (rand() % 100) / 100.0 * 100; // Random y in range 0-100
    }
}

void print_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = 1e9;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].center);
            if (dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].count] = points[i];
        clusters[cluster_index].count++;
    }
}

void update_cluster_centers(Cluster clusters[], int k) {
    for (int j = 0; j < k; j++) {
        double sum_x = 0, sum_y = 0;
        
        for (int l = 0; l < clusters[j].count; l++) {
            sum_x += clusters[j].points[l].coordinates[0];
            sum_y += clusters[j].points[l].coordinates[1];
        }

        if (clusters[j].count > 0) {
            clusters[j].center.coordinates[0] = sum_x / clusters[j].count;
            clusters[j].center.coordinates[1] = sum_y / clusters[j].count;
        }
        
        clusters[j].count = 0; // Reset count for next iteration
    }
}

void k_means_clustering(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];

    // Randomly initialize cluster centers
    for (int i = 0; i < k; i++) {
        clusters[i].center = points[rand() % num_points];
        clusters[i].count = 0;
    }

    int iterations = 0;
    while (iterations < 100) { // Limit iterations to 100 for safety
        assign_points_to_clusters(points, num_points, clusters, k);
        update_cluster_centers(clusters, k);
        iterations++;
    }

    // Print the resulting clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i);
        printf("Center: (%.2f, %.2f)\n", clusters[i].center.coordinates[0], clusters[i].center.coordinates[1]);
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  Point %d: (%.2f, %.2f)\n", j, clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    srand(time(NULL));
    
    int num_points = 50;
    Point points[MAX_POINTS];
    
    initialize_points(points, num_points);
    
    printf("Generated Points:\n");
    print_points(points, num_points);
    
    int k = 3; // Number of clusters
    k_means_clustering(points, num_points, k);
    
    return 0;
}