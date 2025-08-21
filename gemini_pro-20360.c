//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct {
  double x;
  double y;
} Point;

typedef struct {
  Point centroid;
  int num_points;
  Point *points;
} Cluster;

double distance(Point a, Point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int main() {
  // Generate some random points
  Point points[MAX_POINTS];
  for (int i = 0; i < MAX_POINTS; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }

  // Initialize the clusters
  Cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = rand() % 100;
    clusters[i].centroid.y = rand() % 100;
    clusters[i].num_points = 0;
    clusters[i].points = NULL;
  }

  // Assign the points to the clusters
  for (int i = 0; i < MAX_POINTS; i++) {
    double min_distance = INFINITY;
    int min_cluster = -1;
    for (int j = 0; j < MAX_CLUSTERS; j++) {
      double distance_to_centroid = distance(points[i], clusters[j].centroid);
      if (distance_to_centroid < min_distance) {
        min_distance = distance_to_centroid;
        min_cluster = j;
      }
    }
    clusters[min_cluster].num_points++;
    clusters[min_cluster].points = realloc(clusters[min_cluster].points, sizeof(Point) * clusters[min_cluster].num_points);
    clusters[min_cluster].points[clusters[min_cluster].num_points - 1] = points[i];
  }

  // Update the centroids of the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = 0;
    clusters[i].centroid.y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      clusters[i].centroid.x += clusters[i].points[j].x / clusters[i].num_points;
      clusters[i].centroid.y += clusters[i].points[j].y / clusters[i].num_points;
    }
  }

  // Print the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
  }

  return 0;
}