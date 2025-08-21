//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: modular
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

// Function to initialize the data points
void initialize_data_points(DataPoint* data_points, int num_data_points) {
    for (int i = 0; i < num_data_points; i++) {
        data_points[i].x = rand() % 100;
        data_points[i].y = rand() % 100;
    }
}

// Function to initialize the clusters
void initialize_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // Randomly select the centroids of the clusters
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }

    // Assign each data point to the closest cluster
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
        clusters[closest_cluster].num_points++;
        clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(DataPoint));
        clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = data_points[i];
    }
}

// Function to update the centroids of the clusters
void update_centroids(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x;
            clusters[i].centroid.y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x /= clusters[i].num_points;
        clusters[i].centroid.y /= clusters[i].num_points;
    }
}

// Function to assign each data point to the closest cluster
void assign_data_points_to_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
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
        clusters[closest_cluster].num_points++;
        clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(DataPoint));
        clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = data_points[i];
    }
}

// Function to print the clusters
void print_clusters(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Number of points: %d\n", clusters[i].num_points);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("Point %d: (%f, %f)\n", j, clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the data points
    DataPoint data_points[MAX_DATA_POINTS];
    initialize_data_points(data_points, MAX_DATA_POINTS);

    // Initialize the clusters
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, MAX_CLUSTERS, data_points, MAX_DATA_POINTS);

    // Update the centroids of the clusters
    update_centroids(clusters, MAX_CLUSTERS);

    // Assign each data point to the closest cluster
    assign_data_points_to_clusters(clusters, MAX_CLUSTERS, data_points, MAX_DATA_POINTS);

    // Print the clusters
    print_clusters(clusters, MAX_CLUSTERS);

    return 0;
}