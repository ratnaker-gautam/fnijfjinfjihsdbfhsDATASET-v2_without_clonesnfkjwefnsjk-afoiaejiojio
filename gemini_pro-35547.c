//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of clusters and data points
#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100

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

// Function to initialize the clusters
void initialize_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // Randomly select the centroids of the clusters
    for (int i = 0; i < num_clusters; i++) {
        int index = rand() % num_data_points;
        clusters[i].centroid = data_points[index];
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }
}

// Function to assign data points to clusters
void assign_data_points(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // For each data point, find the closest cluster and assign it to that cluster
    for (int i = 0; i < num_data_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(data_points[i].x - clusters[j].centroid.x, 2) + pow(data_points[i].y - clusters[j].centroid.y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, sizeof(DataPoint) * (clusters[closest_cluster].num_points + 1));
        clusters[closest_cluster].points[clusters[closest_cluster].num_points] = data_points[i];
        clusters[closest_cluster].num_points++;
    }
}

// Function to update the centroids of the clusters
void update_centroids(Cluster* clusters, int num_clusters) {
    // For each cluster, calculate the new centroid as the average of the data points in that cluster
    for (int i = 0; i < num_clusters; i++) {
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

// Function to print the clusters
void print_clusters(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Number of points: %d\n", clusters[i].num_points);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Create the data points
    DataPoint data_points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10},
        {11, 12},
        {13, 14},
        {15, 16},
        {17, 18},
        {19, 20}
    };
    int num_data_points = sizeof(data_points) / sizeof(data_points[0]);

    // Create the clusters
    Cluster clusters[MAX_CLUSTERS];
    int num_clusters = 3;

    // Initialize the clusters
    initialize_clusters(clusters, num_clusters, data_points, num_data_points);

    // Assign the data points to the clusters
    assign_data_points(clusters, num_clusters, data_points, num_data_points);

    // Update the centroids of the clusters
    update_centroids(clusters, num_clusters);

    // Print the clusters
    print_clusters(clusters, num_clusters);

    return 0;
}