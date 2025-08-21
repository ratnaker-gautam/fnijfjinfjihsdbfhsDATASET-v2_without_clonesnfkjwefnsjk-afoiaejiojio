//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the maximum number of data points and clusters
#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

// Define the data point structure
typedef struct {
    double x;
    double y;
} DataPoint;

// Define the cluster structure
typedef struct {
    DataPoint centroid;
    int num_points;
    DataPoint* points;
} Cluster;

// Define the function to initialize the data points
void initialize_data_points(DataPoint* data_points, int num_data_points) {
    // Set the random seed
    srand(time(NULL));

    // Generate random data points
    for (int i = 0; i < num_data_points; i++) {
        data_points[i].x = (double)rand() / (double)RAND_MAX;
        data_points[i].y = (double)rand() / (double)RAND_MAX;
    }
}

// Define the function to initialize the clusters
void initialize_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // Assign the first num_clusters data points as the initial centroids
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = data_points[i];
        clusters[i].num_points = 1;
        clusters[i].points = malloc(sizeof(DataPoint) * num_data_points);
        clusters[i].points[0] = data_points[i];
    }
}

// Define the function to assign data points to clusters
void assign_data_points_to_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // For each data point
    for (int i = 0; i < num_data_points; i++) {
        // Find the closest cluster
        int closest_cluster_index = -1;
        double closest_distance = INFINITY;
        for (int j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(data_points[i].x - clusters[j].centroid.x, 2) + pow(data_points[i].y - clusters[j].centroid.y, 2));
            if (distance < closest_distance) {
                closest_distance = distance;
                closest_cluster_index = j;
            }
        }

        // Assign the data point to the closest cluster
        clusters[closest_cluster_index].points[clusters[closest_cluster_index].num_points] = data_points[i];
        clusters[closest_cluster_index].num_points++;
    }
}

// Define the function to update the cluster centroids
void update_cluster_centroids(Cluster* clusters, int num_clusters) {
    // For each cluster
    for (int i = 0; i < num_clusters; i++) {
        // Calculate the average of the data points in the cluster
        double sum_x = 0;
        double sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].num_points;
        clusters[i].centroid.y = sum_y / clusters[i].num_points;
    }
}

// Define the function to print the clusters
void print_clusters(Cluster* clusters, int num_clusters) {
    // For each cluster
    for (int i = 0; i < num_clusters; i++) {
        // Print the cluster centroid
        printf("Cluster %d: (%f, %f)\n", i, clusters[i].centroid.x, clusters[i].centroid.y);

        // Print the data points in the cluster
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  Data point (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

// Define the function to free the memory allocated for the clusters
void free_clusters(Cluster* clusters, int num_clusters) {
    // For each cluster
    for (int i = 0; i < num_clusters; i++) {
        // Free the memory allocated for the data points in the cluster
        free(clusters[i].points);
    }

    // Free the memory allocated for the clusters
    free(clusters);
}

// Main function
int main() {
    // Initialize the data points
    DataPoint data_points[MAX_DATA_POINTS];
    int num_data_points = MAX_DATA_POINTS;
    initialize_data_points(data_points, num_data_points);

    // Initialize the clusters
    Cluster clusters[MAX_CLUSTERS];
    int num_clusters = MAX_CLUSTERS;
    initialize_clusters(clusters, num_clusters, data_points, num_data_points);

    // Assign the data points to the clusters
    assign_data_points_to_clusters(clusters, num_clusters, data_points, num_data_points);

    // Update the cluster centroids
    update_cluster_centroids(clusters, num_clusters);

    // Print the clusters
    print_clusters(clusters, num_clusters);

    // Free the memory allocated for the clusters
    free_clusters(clusters, num_clusters);

    return 0;
}