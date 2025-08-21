//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of data points and dimensions
#define MAX_DATA_POINTS 1000
#define MAX_DIMENSIONS 10

// Define the structure of a data point
typedef struct {
  double data[MAX_DIMENSIONS];
} DataPoint;

// Define the structure of a cluster
typedef struct {
  DataPoint centroid;
  int num_points;
  DataPoint points[MAX_DATA_POINTS];
} Cluster;

// Function to initialize a data point
void init_data_point(DataPoint *data_point, double *data) {
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    data_point->data[i] = data[i];
  }
}

// Function to initialize a cluster
void init_cluster(Cluster *cluster, DataPoint *centroid) {
  cluster->centroid = *centroid;
  cluster->num_points = 0;
}

// Function to calculate the distance between two data points
double distance(DataPoint *a, DataPoint *b) {
  double sum = 0;
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    sum += pow(a->data[i] - b->data[i], 2);
  }
  return sqrt(sum);
}

// Function to assign a data point to a cluster
void assign_data_point(DataPoint *data_point, Cluster *clusters, int num_clusters) {
  double min_distance = INFINITY;
  int min_cluster_index = -1;
  for (int i = 0; i < num_clusters; i++) {
    double distance_to_centroid = distance(data_point, &clusters[i].centroid);
    if (distance_to_centroid < min_distance) {
      min_distance = distance_to_centroid;
      min_cluster_index = i;
    }
  }
  clusters[min_cluster_index].points[clusters[min_cluster_index].num_points++] = *data_point;
}

// Function to update the centroid of a cluster
void update_centroid(Cluster *cluster) {
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    cluster->centroid.data[i] = 0;
    for (int j = 0; j < cluster->num_points; j++) {
      cluster->centroid.data[i] += cluster->points[j].data[i];
    }
    cluster->centroid.data[i] /= cluster->num_points;
  }
}

// Function to perform k-means clustering
void k_means(DataPoint *data_points, int num_data_points, int num_clusters) {
  // Initialize the clusters
  Cluster clusters[num_clusters];
  for (int i = 0; i < num_clusters; i++) {
    init_cluster(&clusters[i], &data_points[i]);
  }

  // Assign the data points to the clusters
  for (int i = num_clusters; i < num_data_points; i++) {
    assign_data_point(&data_points[i], clusters, num_clusters);
  }

  // Update the centroids of the clusters
  for (int i = 0; i < num_clusters; i++) {
    update_centroid(&clusters[i]);
  }

  // Repeat the previous three steps until the centroids no longer change
  int converged = 0;
  while (!converged) {
    converged = 1;
    for (int i = 0; i < num_clusters; i++) {
      Cluster old_cluster = clusters[i];
      update_centroid(&clusters[i]);
      if (distance(&old_cluster.centroid, &clusters[i].centroid) > 0.001) {
        converged = 0;
      }
    }
    if (!converged) {
      for (int i = num_clusters; i < num_data_points; i++) {
        assign_data_point(&data_points[i], clusters, num_clusters);
      }
    }
  }

  // Print the clusters
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      for (int k = 0; k < MAX_DIMENSIONS; k++) {
        printf("%f ", clusters[i].points[j].data[k]);
      }
      printf("\n");
    }
    printf("\n");
  }
}

int main() {
  // Define the data points
  DataPoint data_points[] = {
    {{1, 2, 3, 4, 5}},
    {{6, 7, 8, 9, 10}},
    {{11, 12, 13, 14, 15}},
    {{16, 17, 18, 19, 20}},
    {{21, 22, 23, 24, 25}},
    {{26, 27, 28, 29, 30}},
    {{31, 32, 33, 34, 35}},
    {{36, 37, 38, 39, 40}},
    {{41, 42, 43, 44, 45}},
    {{46, 47, 48, 49, 50}}
  };

  // Perform k-means clustering
  k_means(data_points, 10, 3);

  return 0;
}