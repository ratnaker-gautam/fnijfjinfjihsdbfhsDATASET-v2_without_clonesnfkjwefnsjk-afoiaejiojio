//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: realistic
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
} data_point;

// Define the cluster structure
typedef struct {
  data_point centroid;
  int num_points;
  data_point* points;
} cluster;

// Define the function to initialize the clusters
void initialize_clusters(cluster* clusters, int num_clusters, data_point* data_points, int num_data_points) {
  // Randomly select the centroids of the clusters
  for (int i = 0; i < num_clusters; i++) {
    int index = rand() % num_data_points;
    clusters[i].centroid = data_points[index];
    clusters[i].num_points = 0;
    clusters[i].points = NULL;
  }
}

// Define the function to assign the data points to the clusters
void assign_data_points(cluster* clusters, int num_clusters, data_point* data_points, int num_data_points) {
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
    clusters[closest_cluster].num_points++;
    clusters[closest_cluster].points = (data_point*)realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(data_point));
    clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = data_points[i];
  }
}

// Define the function to update the centroids of the clusters
void update_centroids(cluster* clusters, int num_clusters) {
  // For each cluster, calculate the new centroid as the average of the data points in the cluster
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

// Define the function to print the clusters
void print_clusters(cluster* clusters, int num_clusters) {
  // For each cluster, print the centroid and the data points in the cluster
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i + 1);
    printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("Data point: (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the data points
  data_point data_points[] = {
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

  // Create the clusters
  cluster clusters[MAX_CLUSTERS];

  // Initialize the clusters
  initialize_clusters(clusters, MAX_CLUSTERS, data_points, sizeof(data_points) / sizeof(data_points[0]));

  // Assign the data points to the clusters
  assign_data_points(clusters, MAX_CLUSTERS, data_points, sizeof(data_points) / sizeof(data_points[0]));

  // Update the centroids of the clusters
  update_centroids(clusters, MAX_CLUSTERS);

  // Print the clusters
  print_clusters(clusters, MAX_CLUSTERS);

  return 0;
}