//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA 1000
#define MAX_CLUSTERS 10

typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  Point centroid;
  int num_points;
  Point* points;
} Cluster;

double distance(Point a, Point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

Point mean(Point* points, int num_points) {
  Point centroid;
  centroid.x = 0;
  centroid.y = 0;
  for (int i = 0; i < num_points; i++) {
    centroid.x += points[i].x;
    centroid.y += points[i].y;
  }
  centroid.x /= num_points;
  centroid.y /= num_points;
  return centroid;
}

int main() {
  // Generate some random data
  Point data[MAX_DATA];
  for (int i = 0; i < MAX_DATA; i++) {
    data[i].x = rand() / (double)RAND_MAX;
    data[i].y = rand() / (double)RAND_MAX;
  }

  // Initialize the clusters
  Cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = rand() / (double)RAND_MAX;
    clusters[i].centroid.y = rand() / (double)RAND_MAX;
    clusters[i].num_points = 0;
    clusters[i].points = NULL;
  }

  // Assign each data point to the closest cluster
  for (int i = 0; i < MAX_DATA; i++) {
    double min_distance = INFINITY;
    int closest_cluster = -1;
    for (int j = 0; j < MAX_CLUSTERS; j++) {
      double distance_to_cluster = distance(data[i], clusters[j].centroid);
      if (distance_to_cluster < min_distance) {
        min_distance = distance_to_cluster;
        closest_cluster = j;
      }
    }
    clusters[closest_cluster].num_points++;
    clusters[closest_cluster].points = realloc(clusters[closest_cluster].points, clusters[closest_cluster].num_points * sizeof(Point));
    clusters[closest_cluster].points[clusters[closest_cluster].num_points - 1] = data[i];
  }

  // Update the centroids of the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid = mean(clusters[i].points, clusters[i].num_points);
  }

  // Print the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    printf("  Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
    printf("  Number of points: %d\n", clusters[i].num_points);
  }

  return 0;
}