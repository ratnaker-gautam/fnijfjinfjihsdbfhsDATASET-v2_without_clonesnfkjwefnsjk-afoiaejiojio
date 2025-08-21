//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    int num_data_points;
    DataPoint* data_points;
} Cluster;

// Define the function to calculate the distance between two data points
double distance(DataPoint p1, DataPoint p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Define the function to initialize the clusters
void initialize_clusters(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // Assign the first num_clusters data points as the centroids of the clusters
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = data_points[i];
        clusters[i].num_data_points = 0;
        clusters[i].data_points = NULL;
    }
}

// Define the function to assign data points to clusters
void assign_data_points(Cluster* clusters, int num_clusters, DataPoint* data_points, int num_data_points) {
    // For each data point
    for (int i = 0; i < num_data_points; i++) {
        // Find the closest cluster
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance_to_cluster = distance(data_points[i], clusters[j].centroid);
            if (distance_to_cluster < min_distance) {
                min_distance = distance_to_cluster;
                closest_cluster = j;
            }
        }

        // Assign the data point to the closest cluster
        clusters[closest_cluster].num_data_points++;
        clusters[closest_cluster].data_points = realloc(clusters[closest_cluster].data_points, clusters[closest_cluster].num_data_points * sizeof(DataPoint));
        clusters[closest_cluster].data_points[clusters[closest_cluster].num_data_points - 1] = data_points[i];
    }
}

// Define the function to update the centroids of the clusters
void update_centroids(Cluster* clusters, int num_clusters) {
    // For each cluster
    for (int i = 0; i < num_clusters; i++) {
        // Calculate the new centroid as the average of the data points in the cluster
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < clusters[i].num_data_points; j++) {
            clusters[i].centroid.x += clusters[i].data_points[j].x;
            clusters[i].centroid.y += clusters[i].data_points[j].y;
        }
        clusters[i].centroid.x /= clusters[i].num_data_points;
        clusters[i].centroid.y /= clusters[i].num_data_points;
    }
}

// Define the function to print the clusters
void print_clusters(Cluster* clusters, int num_clusters) {
    // For each cluster
    for (int i = 0; i < num_clusters; i++) {
        // Print the centroid of the cluster
        printf("Cluster %d:\n", i);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);

        // Print the data points in the cluster
        for (int j = 0; j < clusters[i].num_data_points; j++) {
            printf("Data point: (%f, %f)\n", clusters[i].data_points[j].x, clusters[i].data_points[j].y);
        }

        printf("\n");
    }
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the data points
    DataPoint data_points[MAX_DATA_POINTS];
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        data_points[i].x = rand() % 100;
        data_points[i].y = rand() % 100;
    }

    // Initialize the clusters
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, MAX_CLUSTERS, data_points, MAX_DATA_POINTS);

    // Assign the data points to the clusters
    assign_data_points(clusters, MAX_CLUSTERS, data_points, MAX_DATA_POINTS);

    // Update the centroids of the clusters
    update_centroids(clusters, MAX_CLUSTERS);

    // Print the clusters
    print_clusters(clusters, MAX_CLUSTERS);

    return 0;
}