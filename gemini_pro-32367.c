//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of clusters and data points
#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100

// Define the data structure for a data point
typedef struct {
  double x;
  double y;
} DataPoint;

// Define the data structure for a cluster
typedef struct {
  DataPoint centroid;
  int num_points;
  DataPoint* points;
} Cluster;

// Declare the global variables
int num_clusters;
int num_data_points;
DataPoint* data_points;
Cluster* clusters;

// Function to initialize the data structures
void initialize() {
  // Read the number of clusters and data points from the user
  printf("Enter the number of clusters: ");
  scanf("%d", &num_clusters);
  printf("Enter the number of data points: ");
  scanf("%d", &num_data_points);

  // Allocate memory for the data structures
  data_points = (DataPoint*) malloc(sizeof(DataPoint) * num_data_points);
  clusters = (Cluster*) malloc(sizeof(Cluster) * num_clusters);

  // Initialize the data points
  for (int i = 0; i < num_data_points; i++) {
    printf("Enter the x-coordinate of data point %d: ", i + 1);
    scanf("%lf", &data_points[i].x);
    printf("Enter the y-coordinate of data point %d: ", i + 1);
    scanf("%lf", &data_points[i].y);
  }

  // Initialize the clusters
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].centroid.x = 0.0;
    clusters[i].centroid.y = 0.0;
    clusters[i].num_points = 0;
    clusters[i].points = NULL;
  }
}

// Function to calculate the distance between two data points
double distance(DataPoint a, DataPoint b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to assign data points to clusters
void assign_data_points() {
  // For each data point
  for (int i = 0; i < num_data_points; i++) {
    // Find the closest cluster
    int closest_cluster = -1;
    double closest_distance = INFINITY;
    for (int j = 0; j < num_clusters; j++) {
      double distance_to_cluster = distance(data_points[i], clusters[j].centroid);
      if (distance_to_cluster < closest_distance) {
        closest_cluster = j;
        closest_distance = distance_to_cluster;
      }
    }

    // Assign the data point to the closest cluster
    clusters[closest_cluster].num_points++;
    clusters[closest_cluster].points = (DataPoint*) realloc(clusters[closest_cluster].points, sizeof(DataPoint) * clusters[closest_cluster].num_points);
    clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = data_points[i];
  }
}

// Function to update the centroids of the clusters
void update_centroids() {
  // For each cluster
  for (int i = 0; i < num_clusters; i++) {
    // Calculate the new centroid
    clusters[i].centroid.x = 0.0;
    clusters[i].centroid.y = 0.0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      clusters[i].centroid.x += clusters[i].points[j].x / clusters[i].num_points;
      clusters[i].centroid.y += clusters[i].points[j].y / clusters[i].num_points;
    }
  }
}

// Function to print the clusters
void print_clusters() {
  // For each cluster
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i);
    // Print the centroid
    printf("Centroid: (%.2lf, %.2lf)\n", clusters[i].centroid.x, clusters[i].centroid.y);
    // Print the data points
    printf("Data points:\n");
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%.2lf, %.2lf)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }
}

// Function to run the clustering algorithm
void run_clustering() {
  // Initialize the data structures
  initialize();

  // Assign data points to clusters
  assign_data_points();

  // Update the centroids of the clusters
  update_centroids();

  // Print the clusters
  print_clusters();
}

// Main function
int main() {
  // Run the clustering algorithm
  run_clustering();

  return 0;
}