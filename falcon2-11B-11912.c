//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a struct to hold a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// Define a struct to hold the result of clustering
typedef struct {
    int cluster;
    double mean_x;
    double mean_y;
} ClusterResult;

// Function to calculate the distance between two data points
double distance(const DataPoint *a, const DataPoint *b) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    return sqrt(dx * dx + dy * dy);
}

// Function to calculate the centroid of a set of data points
void calc_centroid(ClusterResult *result, DataPoint *points, int num_points) {
    double sum_x = 0;
    double sum_y = 0;
    for (int i = 0; i < num_points; i++) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }
    result->mean_x = sum_x / num_points;
    result->mean_y = sum_y / num_points;
}

// Function to assign data points to clusters
void assign_clusters(DataPoint *points, int num_points, int k, ClusterResult *clusters) {
    for (int i = 0; i < num_points; i++) {
        int min_dist = 1000;
        int min_index = -1;
        for (int j = 0; j < k; j++) {
            double dist = distance(&points[i], &clusters[j]);
            if (dist < min_dist) {
                min_dist = dist;
                min_index = j;
            }
        }
        clusters[min_index].cluster = i;
    }
}

// Function to update the centroids of clusters
void update_centroids(ClusterResult *clusters, DataPoint *points, int num_points, int k) {
    for (int i = 0; i < k; i++) {
        calc_centroid(&clusters[i], &points[clusters[i].cluster], 1);
    }
}

// Function to run the K-means algorithm
void run_k_means(DataPoint *points, int num_points, int k, int max_iterations) {
    ClusterResult clusters[k];
    for (int i = 0; i < k; i++) {
        clusters[i].cluster = -1;
    }
    int iteration = 0;
    while (iteration < max_iterations &&!is_converged(clusters, points, num_points, k)) {
        assign_clusters(points, num_points, k, clusters);
        update_centroids(clusters, points, num_points, k);
        iteration++;
    }
}

// Function to check if the clusters have converged
int is_converged(ClusterResult *clusters, DataPoint *points, int num_points, int k) {
    for (int i = 0; i < k; i++) {
        int num_points_in_cluster = 0;
        for (int j = 0; j < num_points; j++) {
            if (clusters[i].cluster == j) {
                num_points_in_cluster++;
            }
        }
        if (num_points_in_cluster!= 0) {
            for (int j = 0; j < num_points; j++) {
                if (clusters[i].cluster == j) {
                    double dist = distance(&points[j], &clusters[i]);
                    if (dist > 0.001) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

// Function to print the results of clustering
void print_results(ClusterResult *clusters, DataPoint *points, int num_points, int k) {
    for (int i = 0; i < num_points; i++) {
        int cluster = clusters[clusters[i].cluster].cluster;
        printf("Data point %d belongs to cluster %d, with mean (%f, %f)\n", i, cluster,
               clusters[cluster].mean_x, clusters[cluster].mean_y);
    }
}

int main() {
    int num_points = 10;
    int k = 2;
    int max_iterations = 100;
    DataPoint points[num_points];
    for (int i = 0; i < num_points; i++) {
        points[i].x = (double)rand() / RAND_MAX;
        points[i].y = (double)rand() / RAND_MAX;
    }
    ClusterResult clusters[k];
    run_k_means(points, num_points, k, max_iterations);
    print_results(clusters, points, num_points, k);
    return 0;
}