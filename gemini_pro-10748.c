//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
  double x;
  double y;
} point_t;

typedef struct {
  point_t centroid;
  int num_points;
  point_t *points;
} cluster_t;

double distance(point_t a, point_t b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(point_t *points, int num_points, cluster_t *clusters, int num_clusters) {
  for (int i = 0; i < num_points; i++) {
    double min_distance = INFINITY;
    int min_cluster = -1;
    for (int j = 0; j < num_clusters; j++) {
      double dist = distance(points[i], clusters[j].centroid);
      if (dist < min_distance) {
        min_distance = dist;
        min_cluster = j;
      }
    }
    clusters[min_cluster].points = realloc(clusters[min_cluster].points, (clusters[min_cluster].num_points + 1) * sizeof(point_t));
    clusters[min_cluster].points[clusters[min_cluster].num_points] = points[i];
    clusters[min_cluster].num_points++;
  }
}

void update_centroids(cluster_t *clusters, int num_clusters) {
  for (int i = 0; i < num_clusters; i++) {
    double sum_x = 0;
    double sum_y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      sum_x += clusters[i].points[j].x;
      sum_y += clusters[i].points[j].y;
    }
    clusters[i].centroid.x = sum_x / clusters[i].num_points;
    clusters[i].centroid.y = sum_y / clusters[i].num_points;
  }
}

int main() {
  // Get the number of points and clusters
  int num_points;
  int num_clusters;
  printf("Enter the number of points: ");
  scanf("%d", &num_points);
  printf("Enter the number of clusters: ");
  scanf("%d", &num_clusters);

  // Create an array of points
  point_t *points = malloc(num_points * sizeof(point_t));

  // Get the points from the user
  for (int i = 0; i < num_points; i++) {
    printf("Enter the x and y coordinates of point %d: ", i + 1);
    scanf("%lf %lf", &points[i].x, &points[i].y);
  }

  // Create an array of clusters
  cluster_t *clusters = malloc(num_clusters * sizeof(cluster_t));

  // Initialize the clusters with random centroids
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].centroid.x = rand() % 100;
    clusters[i].centroid.y = rand() % 100;
    clusters[i].num_points = 0;
    clusters[i].points = NULL;
  }

  // Assign the points to the clusters
  assign_points_to_clusters(points, num_points, clusters, num_clusters);

  // Update the centroids of the clusters
  update_centroids(clusters, num_clusters);

  // Repeat the previous two steps until the centroids no longer change
  int iterations = 0;
  while (iterations < 100) {
    int changed = 0;
    for (int i = 0; i < num_clusters; i++) {
      double old_x = clusters[i].centroid.x;
      double old_y = clusters[i].centroid.y;
      update_centroids(clusters, num_clusters);
      if (fabs(clusters[i].centroid.x - old_x) > 0.01 || fabs(clusters[i].centroid.y - old_y) > 0.01) {
        changed = 1;
      }
    }
    if (!changed) {
      break;
    }
    iterations++;
  }

  // Print the final clusters
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i + 1);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%lf, %lf)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }

  // Free the memory allocated for the points and clusters
  free(points);
  for (int i = 0; i < num_clusters; i++) {
    free(clusters[i].points);
  }
  free(clusters);

  return 0;
}