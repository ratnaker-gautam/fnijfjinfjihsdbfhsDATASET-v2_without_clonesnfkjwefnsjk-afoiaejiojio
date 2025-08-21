//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} DataPoint;

typedef struct {
    double centroid[DIMENSIONS];
    int point_count;
} Cluster;

void initialize_data_points(DataPoint* data_points, int total_points);
void initialize_clusters(Cluster* clusters, int k);
double euclidean_distance(double* a, double* b);
void assign_clusters(DataPoint* data_points, Cluster* clusters, int total_points, int k);
void update_centroids(DataPoint* data_points, Cluster* clusters, int total_points, int k);
void kmeans(DataPoint* data_points, int total_points, Cluster* clusters, int k);
void print_clusters(Cluster* clusters, int k);
void print_data_points(DataPoint* data_points, int total_points);

int main() {
    srand(time(NULL));
    int k = 3; // Number of clusters
    DataPoint data_points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_data_points(data_points, MAX_POINTS);
    initialize_clusters(clusters, k);
    
    printf("Initial Data Points:\n");
    print_data_points(data_points, MAX_POINTS);

    // Execute K-means clustering
    kmeans(data_points, MAX_POINTS, clusters, k);
  
    // Print clustered results
    printf("\nResulting Clusters:\n");
    print_clusters(clusters, k);
    
    return 0;
}

void initialize_data_points(DataPoint* data_points, int total_points) {
    for (int i = 0; i < total_points; i++) {
        data_points[i].coordinates[0] = (double)(rand() % 100);
        data_points[i].coordinates[1] = (double)(rand() % 100);
        data_points[i].cluster_id = -1; // Not assigned yet
    }
}

void initialize_clusters(Cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = (double)(rand() % 100);
        clusters[i].centroid[1] = (double)(rand() % 100);
        clusters[i].point_count = 0;
    }
}

double euclidean_distance(double* a, double* b) {
    return sqrt(pow(a[0] - b[0], 2) + pow(a[1] - b[1], 2));
}

void assign_clusters(DataPoint* data_points, Cluster* clusters, int total_points, int k) {
    for (int i = 0; i < total_points; i++) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(data_points[i].coordinates, clusters[0].centroid);
        
        for (int j = 1; j < k; j++) {
            double distance = euclidean_distance(data_points[i].coordinates, clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        data_points[i].cluster_id = closest_cluster;
        clusters[closest_cluster].point_count++;
    }
}

void update_centroids(DataPoint* data_points, Cluster* clusters, int total_points, int k) {
    for (int i = 0; i < k; i++) {
        double sum[DIMENSIONS] = {0.0};
        clusters[i].point_count = 0;
        
        for (int j = 0; j < total_points; j++) {
            if (data_points[j].cluster_id == i) {
                sum[0] += data_points[j].coordinates[0];
                sum[1] += data_points[j].coordinates[1];
                clusters[i].point_count++;
            }
        }
        
        if (clusters[i].point_count > 0) {
            clusters[i].centroid[0] = sum[0] / clusters[i].point_count;
            clusters[i].centroid[1] = sum[1] / clusters[i].point_count;
        }
    }
}

void kmeans(DataPoint* data_points, int total_points, Cluster* clusters, int k) {
    int iterations = 0;
    int max_iterations = 100;
    int changed = 1;

    while (iterations < max_iterations && changed) {
        changed = 0;

        assign_clusters(data_points, clusters, total_points, k);
        update_centroids(data_points, clusters, total_points, k);

        iterations++;
    }
}

void print_clusters(Cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) | Points Count: %d\n", 
                i, clusters[i].centroid[0], clusters[i].centroid[1], clusters[i].point_count);
    }
}

void print_data_points(DataPoint* data_points, int total_points) {
    for (int i = 0; i < total_points; i++) {
        printf("Point %d: (%.2f, %.2f) | Cluster ID: %d\n", 
                i, data_points[i].coordinates[0], data_points[i].coordinates[1], data_points[i].cluster_id);
    }
}