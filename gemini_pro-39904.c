//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of clusters and the maximum number of iterations
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

// Define the data structure for a cluster
typedef struct cluster {
  int size;
  double centroid[2];
} cluster;

// Define the data structure for a data point
typedef struct data_point {
  double x;
  double y;
} data_point;

// Function to initialize a cluster
void initialize_cluster(cluster *c, double x, double y) {
  c->size = 1;
  c->centroid[0] = x;
  c->centroid[1] = y;
}

// Function to assign a data point to a cluster
void assign_data_point_to_cluster(data_point *p, cluster *c) {
  c->size++;
  c->centroid[0] = (c->centroid[0] * (c->size - 1) + p->x) / c->size;
  c->centroid[1] = (c->centroid[1] * (c->size - 1) + p->y) / c->size;
}

// Function to calculate the distance between two data points
double distance(data_point *p1, data_point *p2) {
  return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

// Function to find the closest cluster to a data point
cluster *find_closest_cluster(data_point *p, cluster *clusters, int num_clusters) {
  double min_distance = INFINITY;
  cluster *closest_cluster = NULL;
  for (int i = 0; i < num_clusters; i++) {
    double distance_to_cluster = distance(p, &clusters[i]);
    if (distance_to_cluster < min_distance) {
      min_distance = distance_to_cluster;
      closest_cluster = &clusters[i];
    }
  }
  return closest_cluster;
}

// Function to perform k-means clustering
void k_means(data_point *data, int num_data_points, int num_clusters, int max_iterations) {
  // Initialize the clusters
  cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < num_clusters; i++) {
    initialize_cluster(&clusters[i], data[i].x, data[i].y);
  }

  // Iterate over the data points and assign them to the closest cluster
  for (int iteration = 0; iteration < max_iterations; iteration++) {
    for (int i = 0; i < num_data_points; i++) {
      cluster *closest_cluster = find_closest_cluster(&data[i], clusters, num_clusters);
      assign_data_point_to_cluster(&data[i], closest_cluster);
    }

    // Recalculate the centroids of the clusters
    for (int i = 0; i < num_clusters; i++) {
      clusters[i].centroid[0] = 0;
      clusters[i].centroid[1] = 0;
      for (int j = 0; j < clusters[i].size; j++) {
        clusters[i].centroid[0] += data[j].x;
        clusters[i].centroid[1] += data[j].y;
      }
      clusters[i].centroid[0] /= clusters[i].size;
      clusters[i].centroid[1] /= clusters[i].size;
    }
  }

  // Print the clusters
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d: ", i + 1);
    for (int j = 0; j < clusters[i].size; j++) {
      printf("(%f, %f) ", data[j].x, data[j].y);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Define the data points
  data_point data[] = {
    {1.0, 1.0},
    {1.5, 2.0},
    {3.0, 4.0},
    {5.0, 7.0},
    {3.5, 5.0},
    {4.5, 6.0},
    {6.0, 8.0},
    {7.0, 9.0},
    {5.5, 7.5},
    {6.5, 8.5}
  };

  // Define the number of data points and the number of clusters
  int num_data_points = sizeof(data) / sizeof(data[0]);
  int num_clusters = 3;

  // Perform k-means clustering
  k_means(data, num_data_points, num_clusters, MAX_ITERATIONS);

  return 0;
}