//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_CLUSTERS 5
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point *points, int count);
void print_points(Point *points, int count);
void initialize_clusters(Cluster *clusters, int cluster_count, Point *points, int count);
void assign_points_to_clusters(Point *points, int point_count, Cluster *clusters, int cluster_count);
void calculate_centroids(Cluster *clusters, int cluster_count);
double euclidean_distance(Point *p1, Point *p2);
void k_means_clustering(Point *points, int point_count, int cluster_count);
void print_clusters(Cluster *clusters, int cluster_count);

int main() {
    Point points[MAX_POINTS];
    int num_points = 10; // You can change this number
    int k = 3; // Number of clusters
    
    initialize_points(points, num_points);
    printf("Initial Points:\n");
    print_points(points, num_points);
    
    k_means_clustering(points, num_points, k);

    return 0;
}

void initialize_points(Point *points, int count) {
    for (int i = 0; i < count; i++) {
        points[i].coordinates[0] = rand() % 100; // Random x-coordinate
        points[i].coordinates[1] = rand() % 100; // Random y-coordinate
    }
}

void print_points(Point *points, int count) {
    for (int i = 0; i < count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
}

void initialize_clusters(Cluster *clusters, int cluster_count, Point *points, int count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid = points[i]; // Initialize centroids to the first k points
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point *points, int point_count, Cluster *clusters, int cluster_count) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].point_count] = points[i];
        clusters[cluster_index].point_count++;
    }
}

void calculate_centroids(Cluster *clusters, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }
        clusters[i].centroid.coordinates[0] = sum_x / clusters[i].point_count;
        clusters[i].centroid.coordinates[1] = sum_y / clusters[i].point_count;
    }
}

double euclidean_distance(Point *p1, Point *p2) {
    return sqrt(pow(p1->coordinates[0] - p2->coordinates[0], 2) + 
                pow(p1->coordinates[1] - p2->coordinates[1], 2));
}

void k_means_clustering(Point *points, int point_count, int cluster_count) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, cluster_count, points, point_count);
    
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int j = 0; j < cluster_count; j++) {
            clusters[j].point_count = 0; // Reset point counts
        }
        
        assign_points_to_clusters(points, point_count, clusters, cluster_count);
        calculate_centroids(clusters, cluster_count);
    }
    
    printf("Final Clusters:\n");
    print_clusters(clusters, cluster_count);
}

void print_clusters(Cluster *clusters, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}