//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of data points
#define MAX_DATA_POINTS 1000

// Define the maximum number of features
#define MAX_FEATURES 100

// Define the maximum number of clusters
#define MAX_CLUSTERS 10

// Define the data point structure
typedef struct data_point {
  float features[MAX_FEATURES];
  int cluster;
} data_point;

// Define the cluster structure
typedef struct cluster {
  float centroid[MAX_FEATURES];
  int num_points;
} cluster;

// Define the data mining function
void data_mining(data_point data[], int num_data_points, int num_features, int num_clusters) {
  // Initialize the clusters
  cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < num_clusters; i++) {
    for (int j = 0; j < num_features; j++) {
      clusters[i].centroid[j] = 0.0;
    }
    clusters[i].num_points = 0;
  }

  // Assign the data points to the clusters
  for (int i = 0; i < num_data_points; i++) {
    // Find the closest cluster
    int closest_cluster = -1;
    float closest_distance = -1.0;
    for (int j = 0; j < num_clusters; j++) {
      float distance = 0.0;
      for (int k = 0; k < num_features; k++) {
        distance += (data[i].features[k] - clusters[j].centroid[k]) * (data[i].features[k] - clusters[j].centroid[k]);
      }
      distance = sqrt(distance);
      if (closest_cluster == -1 || distance < closest_distance) {
        closest_cluster = j;
        closest_distance = distance;
      }
    }

    // Assign the data point to the closest cluster
    data[i].cluster = closest_cluster;
    clusters[closest_cluster].num_points++;
  }

  // Update the cluster centroids
  for (int i = 0; i < num_clusters; i++) {
    for (int j = 0; j < num_features; j++) {
      clusters[i].centroid[j] = 0.0;
    }
    for (int k = 0; k < num_data_points; k++) {
      if (data[k].cluster == i) {
        for (int j = 0; j < num_features; j++) {
          clusters[i].centroid[j] += data[k].features[j];
        }
      }
    }
    for (int j = 0; j < num_features; j++) {
      clusters[i].centroid[j] /= clusters[i].num_points;
    }
  }

  // Repeat the assignment and update steps until the clusters are stable
  int num_iterations = 0;
  while (num_iterations < 100) {
    int num_changes = 0;
    for (int i = 0; i < num_data_points; i++) {
      // Find the closest cluster
      int closest_cluster = -1;
      float closest_distance = -1.0;
      for (int j = 0; j < num_clusters; j++) {
        float distance = 0.0;
        for (int k = 0; k < num_features; k++) {
          distance += (data[i].features[k] - clusters[j].centroid[k]) * (data[i].features[k] - clusters[j].centroid[k]);
        }
        distance = sqrt(distance);
        if (closest_cluster == -1 || distance < closest_distance) {
          closest_cluster = j;
          closest_distance = distance;
        }
      }

      // If the data point is assigned to a different cluster, update the cluster counts and centroids
      if (data[i].cluster != closest_cluster) {
        num_changes++;
        clusters[data[i].cluster].num_points--;
        clusters[closest_cluster].num_points++;
        data[i].cluster = closest_cluster;
        for (int j = 0; j < num_features; j++) {
          clusters[data[i].cluster].centroid[j] += data[i].features[j];
        }
      }
    }
    for (int i = 0; i < num_clusters; i++) {
      for (int j = 0; j < num_features; j++) {
        clusters[i].centroid[j] /= clusters[i].num_points;
      }
    }

    // If the number of changes is less than a threshold, stop the iteration
    if (num_changes < 10) {
      break;
    }

    num_iterations++;
  }

  // Print the clusters
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < num_data_points; j++) {
      if (data[j].cluster == i) {
        printf("\t");
        for (int k = 0; k < num_features; k++) {
          printf("%f ", data[j].features[k]);
        }
        printf("\n");
      }
    }
  }
}

// Define the main function
int main() {
  // Initialize the data points
  data_point data[] = {
    { { 1.0, 2.0, 3.0 }, 0 },
    { { 4.0, 5.0, 6.0 }, 0 },
    { { 7.0, 8.0, 9.0 }, 0 },
    { { 10.0, 11.0, 12.0 }, 0 },
    { { 13.0, 14.0, 15.0 }, 0 },
    { { 16.0, 17.0, 18.0 }, 0 },
    { { 19.0, 20.0, 21.0 }, 0 },
    { { 22.0, 23.0, 24.0 }, 0 },
    { { 25.0, 26.0, 27.0 }, 0 },
    { { 28.0, 29.0, 30.0 }, 0 }
  };

  // Set the number of data points, features, and clusters
  int num_data_points = sizeof(data) / sizeof(data[0]);
  int num_features = sizeof(data[0].features) / sizeof(data[0].features[0]);
  int num_clusters = 3;

  // Call the data mining function
  data_mining(data, num_data_points, num_features, num_clusters);

  return 0;
}