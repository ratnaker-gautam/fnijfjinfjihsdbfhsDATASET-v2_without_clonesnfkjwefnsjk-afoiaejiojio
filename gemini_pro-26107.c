//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double x, y;
} Point;

typedef struct {
  Point centroid;
  int num_points;
  double total_distance;
} Cluster;

int main() {
  // Initialize the data points
  Point data[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};
  int num_data = sizeof(data) / sizeof(data[0]);

  // Initialize the clusters
  Cluster clusters[] = {{0, 0}, {0, 0}};
  int num_clusters = sizeof(clusters) / sizeof(clusters[0]);

  // Run the clustering algorithm
  for (int i = 0; i < num_data; i++) {
    // Find the closest cluster to the data point
    int closest_cluster = 0;
    double min_distance = INFINITY;
    for (int j = 0; j < num_clusters; j++) {
      double distance = sqrt(pow(data[i].x - clusters[j].centroid.x, 2) +
                              pow(data[i].y - clusters[j].centroid.y, 2));
      if (distance < min_distance) {
        min_distance = distance;
        closest_cluster = j;
      }
    }

    // Update the cluster
    clusters[closest_cluster].centroid.x +=
        (data[i].x - clusters[closest_cluster].centroid.x) /
        (clusters[closest_cluster].num_points + 1);
    clusters[closest_cluster].centroid.y +=
        (data[i].y - clusters[closest_cluster].centroid.y) /
        (clusters[closest_cluster].num_points + 1);
    clusters[closest_cluster].total_distance += min_distance;
    clusters[closest_cluster].num_points++;
  }

  // Print the results
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i);
    printf("  Centroid: (%f, %f)\n", clusters[i].centroid.x,
           clusters[i].centroid.y);
    printf("  Num points: %d\n", clusters[i].num_points);
    printf("  Total distance: %f\n", clusters[i].total_distance);
  }

  return 0;
}