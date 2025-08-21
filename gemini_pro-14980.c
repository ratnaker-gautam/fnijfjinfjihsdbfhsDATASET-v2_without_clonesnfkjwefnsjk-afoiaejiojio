//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of data points and clusters
#define MAX_DATA_POINTS 1000
#define MAX_CLUSTERS 10

// Define the data structure for a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// Define the data structure for a cluster
typedef struct {
    double centroid_x;
    double centroid_y;
    int num_points;
} Cluster;

// Function to initialize the data points
void initialize_data_points(DataPoint *data_points, int num_data_points) {
    for (int i = 0; i < num_data_points; i++) {
        data_points[i].x = rand() % 1000;
        data_points[i].y = rand() % 1000;
    }
}

// Function to initialize the clusters
void initialize_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid_x = rand() % 1000;
        clusters[i].centroid_y = rand() % 1000;
        clusters[i].num_points = 0;
    }
}

// Function to assign data points to clusters
void assign_data_points_to_clusters(DataPoint *data_points, int num_data_points, Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_data_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(data_points[i].x - clusters[j].centroid_x, 2) + pow(data_points[i].y - clusters[j].centroid_y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].num_points++;
    }
}

// Function to update the centroids of the clusters
void update_cluster_centroids(DataPoint *data_points, int num_data_points, Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < num_data_points; j++) {
            if (clusters[i].num_points == 0) {
                continue;
            }
            sum_x += data_points[j].x;
            sum_y += data_points[j].y;
        }
        clusters[i].centroid_x = sum_x / clusters[i].num_points;
        clusters[i].centroid_y = sum_y / clusters[i].num_points;
    }
}

// Function to print the clusters
void print_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid_x, clusters[i].centroid_y);
        printf("Number of points: %d\n", clusters[i].num_points);
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the data points
    DataPoint data_points[MAX_DATA_POINTS];
    int num_data_points = 1000;
    initialize_data_points(data_points, num_data_points);

    // Create the clusters
    Cluster clusters[MAX_CLUSTERS];
    int num_clusters = 10;
    initialize_clusters(clusters, num_clusters);

    // Assign the data points to the clusters
    assign_data_points_to_clusters(data_points, num_data_points, clusters, num_clusters);

    // Update the centroids of the clusters
    update_cluster_centroids(data_points, num_data_points, clusters, num_clusters);

    // Print the clusters
    print_clusters(clusters, num_clusters);

    return 0;
}