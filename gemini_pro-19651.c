//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct point {
  double x;
  double y;
} point;

typedef struct cluster {
  point centroid;
  int num_points;
  point* points;
} cluster;

double distance(point p1, point p2) {
  return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void assign_points_to_clusters(point* points, int num_points, cluster* clusters, int num_clusters) {
  for (int i = 0; i < num_points; i++) {
    double min_distance = INFINITY;
    int closest_cluster = -1;
    for (int j = 0; j < num_clusters; j++) {
      double distance_to_centroid = distance(points[i], clusters[j].centroid);
      if (distance_to_centroid < min_distance) {
        min_distance = distance_to_centroid;
        closest_cluster = j;
      }
    }
    clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
  }
}

void update_centroids(cluster* clusters, int num_clusters) {
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].centroid.x = 0;
    clusters[i].centroid.y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      clusters[i].centroid.x += clusters[i].points[j].x;
      clusters[i].centroid.y += clusters[i].points[j].y;
    }
    clusters[i].centroid.x /= clusters[i].num_points;
    clusters[i].centroid.y /= clusters[i].num_points;
  }
}

int main() {
  // Generate some random points
  point points[MAX_POINTS];
  for (int i = 0; i < MAX_POINTS; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }

  // Initialize the clusters
  cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i].centroid.x = rand() % 100;
    clusters[i].centroid.y = rand() % 100;
    clusters[i].num_points = 0;
    clusters[i].points = malloc(sizeof(point) * MAX_POINTS);
  }

  // Assign the points to the clusters
  assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);

  // Update the centroids
  update_centroids(clusters, MAX_CLUSTERS);

  // Repeat the previous two steps until the centroids no longer change
  int converged = 0;
  while (!converged) {
    converged = 1;
    for (int i = 0; i < MAX_CLUSTERS; i++) {
      point old_centroid = clusters[i].centroid;
      update_centroids(clusters, MAX_CLUSTERS);
      if (distance(old_centroid, clusters[i].centroid) > 0.01) {
        converged = 0;
        break;
      }
    }
  }

  // Print the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d: \n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
  }

  return 0;
}