//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100

typedef struct {
  int x;
  int y;
} point_t;

typedef struct {
  point_t centroid;
  int num_points;
  point_t points[MAX_DATA_POINTS];
} cluster_t;

int main() {
  // Generate some random data points
  point_t data_points[MAX_DATA_POINTS];
  for (int i = 0; i < MAX_DATA_POINTS; i++) {
    data_points[i].x = rand() % 100;
    data_points[i].y = rand() % 100;
  }

  // Initialize the clusters
  cluster_t clusters[MAX_CLUSTERS];
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = 0;
    clusters[i].centroid.y = 0;
    clusters[i].num_points = 0;
  }

  // Assign each data point to the nearest cluster
  for (int i = 0; i < MAX_DATA_POINTS; i++) {
    int nearest_cluster = 0;
    double nearest_distance = sqrt(pow(data_points[i].x - clusters[0].centroid.x, 2) + pow(data_points[i].y - clusters[0].centroid.y, 2));
    for (int j = 1; j < MAX_CLUSTERS; j++) {
      double distance = sqrt(pow(data_points[i].x - clusters[j].centroid.x, 2) + pow(data_points[i].y - clusters[j].centroid.y, 2));
      if (distance < nearest_distance) {
        nearest_cluster = j;
        nearest_distance = distance;
      }
    }
    clusters[nearest_cluster].points[clusters[nearest_cluster].num_points] = data_points[i];
    clusters[nearest_cluster].num_points++;
  }

  // Calculate the new centroids of the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = 0;
    clusters[i].centroid.y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      clusters[i].centroid.x += clusters[i].points[j].x;
      clusters[i].centroid.y += clusters[i].points[j].y;
    }
    clusters[i].centroid.x /= clusters[i].num_points;
    clusters[i].centroid.y /= clusters[i].num_points;
  }

  // Repeat the previous steps until the centroids no longer change
  int num_iterations = 0;
  while (1) {
    int num_changed_centroids = 0;
    for (int i = 0; i < MAX_CLUSTERS; i++) {
      point_t old_centroid = clusters[i].centroid;
      // Reassign each data point to the nearest cluster
      for (int j = 0; j < MAX_DATA_POINTS; j++) {
        int nearest_cluster = 0;
        double nearest_distance = sqrt(pow(data_points[j].x - clusters[0].centroid.x, 2) + pow(data_points[j].y - clusters[0].centroid.y, 2));
        for (int k = 1; k < MAX_CLUSTERS; k++) {
          double distance = sqrt(pow(data_points[j].x - clusters[k].centroid.x, 2) + pow(data_points[j].y - clusters[k].centroid.y, 2));
          if (distance < nearest_distance) {
            nearest_cluster = k;
            nearest_distance = distance;
          }
        }
        clusters[nearest_cluster].points[clusters[nearest_cluster].num_points] = data_points[j];
        clusters[nearest_cluster].num_points++;
      }
      // Calculate the new centroid of the cluster
      clusters[i].centroid.x = 0;
      clusters[i].centroid.y = 0;
      for (int j = 0; j < clusters[i].num_points; j++) {
        clusters[i].centroid.x += clusters[i].points[j].x;
        clusters[i].centroid.y += clusters[i].points[j].y;
      }
      clusters[i].centroid.x /= clusters[i].num_points;
      clusters[i].centroid.y /= clusters[i].num_points;
      // Check if the centroid has changed
      if (clusters[i].centroid.x != old_centroid.x || clusters[i].centroid.y != old_centroid.y) {
        num_changed_centroids++;
      }
    }
    if (num_changed_centroids == 0) {
      break;
    }
    num_iterations++;
  }

  // Print the final clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%d, %d)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }

  return 0;
}