//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: dynamic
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

double distance(point a, point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

cluster* create_cluster(point centroid) {
  cluster* c = malloc(sizeof(cluster));
  c->centroid = centroid;
  c->num_points = 0;
  c->points = NULL;
  return c;
}

void add_point_to_cluster(cluster* c, point p) {
  c->num_points++;
  c->points = realloc(c->points, c->num_points * sizeof(point));
  c->points[c->num_points - 1] = p;
}

double cluster_error(cluster* c) {
  double error = 0;
  for (int i = 0; i < c->num_points; i++) {
    error += distance(c->centroid, c->points[i]);
  }
  return error;
}

cluster* kmeans(point* points, int num_points, int num_clusters) {
  // Initialize clusters
  cluster* clusters = malloc(num_clusters * sizeof(cluster));
  for (int i = 0; i < num_clusters; i++) {
    clusters[i] = *create_cluster((point){ .x = (double)rand() / RAND_MAX, .y = (double)rand() / RAND_MAX });
  }

  // Iterate until clusters converge
  int converged = 0;
  while (!converged) {
    // Assign points to clusters
    for (int i = 0; i < num_points; i++) {
      double min_distance = INFINITY;
      int min_cluster = -1;
      for (int j = 0; j < num_clusters; j++) {
        double distance_to_cluster = distance(points[i], clusters[j].centroid);
        if (distance_to_cluster < min_distance) {
          min_distance = distance_to_cluster;
          min_cluster = j;
        }
      }
      add_point_to_cluster(&clusters[min_cluster], points[i]);
    }

    // Update cluster centroids
    for (int i = 0; i < num_clusters; i++) {
      double avg_x = 0;
      double avg_y = 0;
      for (int j = 0; j < clusters[i].num_points; j++) {
        avg_x += clusters[i].points[j].x;
        avg_y += clusters[i].points[j].y;
      }
      clusters[i].centroid.x = avg_x / clusters[i].num_points;
      clusters[i].centroid.y = avg_y / clusters[i].num_points;
    }

    // Check for convergence
    converged = 1;
    for (int i = 0; i < num_clusters; i++) {
      if (cluster_error(&clusters[i]) > 0.01) {
        converged = 0;
        break;
      }
    }
  }

  return clusters;
}

int main() {
  // Generate random points
  point points[MAX_POINTS];
  for (int i = 0; i < MAX_POINTS; i++) {
    points[i] = (point){ .x = (double)rand() / RAND_MAX, .y = (double)rand() / RAND_MAX };
  }

  // Cluster the points using k-means
  cluster* clusters = kmeans(points, MAX_POINTS, MAX_CLUSTERS);

  // Print the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
  }

  // Free the clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    free(clusters[i].points);
    free(&clusters[i]);
  }
  free(clusters);

  return 0;
}