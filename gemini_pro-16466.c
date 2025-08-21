//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: portable
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct point {
  double x;
  double y;
} point;

typedef struct cluster {
  point center;
  int num_points;
  point* points;
} cluster;

double distance(point a, point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(point* points, int num_points, cluster* clusters, int num_clusters) {
  for (int i = 0; i < num_points; i++) {
    double min_distance = INFINITY;
    int closest_cluster = -1;
    for (int j = 0; j < num_clusters; j++) {
      double dist = distance(points[i], clusters[j].center);
      if (dist < min_distance) {
        min_distance = dist;
        closest_cluster = j;
      }
    }
    clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
  }
}

void update_cluster_centers(cluster* clusters, int num_clusters) {
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].center.x = 0;
    clusters[i].center.y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      clusters[i].center.x += clusters[i].points[j].x;
      clusters[i].center.y += clusters[i].points[j].y;
    }
    clusters[i].center.x /= clusters[i].num_points;
    clusters[i].center.y /= clusters[i].num_points;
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
    clusters[i].center.x = rand() % 100;
    clusters[i].center.y = rand() % 100;
    clusters[i].num_points = 0;
    clusters[i].points = malloc(MAX_POINTS * sizeof(point));
  }

  // Assign the points to the clusters
  assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);

  // Update the cluster centers
  update_cluster_centers(clusters, MAX_CLUSTERS);

  // Repeat the previous two steps until the clusters no longer change
  int num_iterations = 0;
  while (1) {
    int changed = 0;
    for (int i = 0; i < MAX_CLUSTERS; i++) {
      int prev_num_points = clusters[i].num_points;
      assign_points_to_clusters(points, MAX_POINTS, clusters, MAX_CLUSTERS);
      if (clusters[i].num_points != prev_num_points) {
        changed = 1;
      }
    }
    update_cluster_centers(clusters, MAX_CLUSTERS);
    if (!changed) {
      break;
    }
    num_iterations++;
  }

  // Print the final clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
  }

  // Free the memory allocated for the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    free(clusters[i].points);
  }

  return 0;
}