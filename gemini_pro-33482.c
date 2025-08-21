//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of data points
#define NUM_POINTS 10

// Define the number of clusters
#define NUM_CLUSTERS 3

// Define the maximum number of iterations
#define MAX_ITERATIONS 100

// Define the data points
double data_points[NUM_POINTS][2] = {
  {1.0, 1.0},
  {1.5, 1.5},
  {2.0, 2.0},
  {2.5, 2.5},
  {3.0, 3.0},
  {3.5, 3.5},
  {4.0, 4.0},
  {4.5, 4.5},
  {5.0, 5.0},
  {5.5, 5.5}
};

// Define the cluster centers
double cluster_centers[NUM_CLUSTERS][2] = {
  {2.0, 2.0},
  {3.0, 3.0},
  {4.0, 4.0}
};

// Function to calculate the distance between two points
double distance(double point1[2], double point2[2]) {
  double dx = point1[0] - point2[0];
  double dy = point1[1] - point2[1];
  return sqrt(dx * dx + dy * dy);
}

// Function to assign each data point to the closest cluster
void assign_clusters(double data_points[NUM_POINTS][2], double cluster_centers[NUM_CLUSTERS][2]) {
  for (int i = 0; i < NUM_POINTS; i++) {
    double min_distance = INFINITY;
    int closest_cluster = -1;
    for (int j = 0; j < NUM_CLUSTERS; j++) {
      double distance_to_cluster = distance(data_points[i], cluster_centers[j]);
      if (distance_to_cluster < min_distance) {
        min_distance = distance_to_cluster;
        closest_cluster = j;
      }
    }
    data_points[i][2] = closest_cluster;
  }
}

// Function to update the cluster centers
void update_cluster_centers(double data_points[NUM_POINTS][2], double cluster_centers[NUM_CLUSTERS][2]) {
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    double sum_x = 0.0;
    double sum_y = 0.0;
    int num_points_in_cluster = 0;
    for (int j = 0; j < NUM_POINTS; j++) {
      if (data_points[j][2] == i) {
        sum_x += data_points[j][0];
        sum_y += data_points[j][1];
        num_points_in_cluster++;
      }
    }
    cluster_centers[i][0] = sum_x / num_points_in_cluster;
    cluster_centers[i][1] = sum_y / num_points_in_cluster;
  }
}

// Function to perform the k-means clustering algorithm
void k_means(double data_points[NUM_POINTS][2], double cluster_centers[NUM_CLUSTERS][2]) {
  // Assign each data point to the closest cluster
  assign_clusters(data_points, cluster_centers);

  for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
    // Update the cluster centers
    update_cluster_centers(data_points, cluster_centers);

    // Reassign each data point to the closest cluster
    assign_clusters(data_points, cluster_centers);
  }
}

// Function to print the clustering results
void print_results(double data_points[NUM_POINTS][2]) {
  for (int i = 0; i < NUM_POINTS; i++) {
    printf("Data point (%f, %f) belongs to cluster %d\n", data_points[i][0], data_points[i][1], (int)data_points[i][2]);
  }
}

int main() {
  // Perform the k-means clustering algorithm
  k_means(data_points, cluster_centers);

  // Print the clustering results
  print_results(data_points);

  return 0;
}