//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
  double x;
  double y;
} point;

typedef struct {
  point centroid;
  int num_points;
  point* points;
} cluster;

cluster* create_cluster(point centroid) {
  cluster* c = malloc(sizeof(cluster));
  c->centroid = centroid;
  c->num_points = 0;
  c->points = NULL;
  return c;
}

void add_point_to_cluster(cluster* c, point p) {
  c->points = realloc(c->points, sizeof(point) * (c->num_points + 1));
  c->points[c->num_points] = p;
  c->num_points++;
}

double distance(point a, point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

cluster* find_closest_cluster(point p, cluster* clusters, int num_clusters) {
  double min_distance = INFINITY;
  cluster* closest_cluster = NULL;
  for (int i = 0; i < num_clusters; i++) {
    double d = distance(p, clusters[i].centroid);
    if (d < min_distance) {
      min_distance = d;
      closest_cluster = &clusters[i];
    }
  }
  return closest_cluster;
}

void update_cluster_centroids(cluster* clusters, int num_clusters) {
  for (int i = 0; i < num_clusters; i++) {
    double x = 0, y = 0;
    for (int j = 0; j < clusters[i].num_points; j++) {
      x += clusters[i].points[j].x;
      y += clusters[i].points[j].y;
    }
    clusters[i].centroid.x = x / clusters[i].num_points;
    clusters[i].centroid.y = y / clusters[i].num_points;
  }
}

int main() {
  // Generate some random points
  point points[MAX_POINTS];
  for (int i = 0; i < MAX_POINTS; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }

  // Initialize clusters
  cluster clusters[MAX_CLUSTERS];
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i] = *create_cluster((point){rand() % 100, rand() % 100});
  }

  // Assign points to clusters
  for (int i = 0; i < MAX_POINTS; i++) {
    cluster* closest_cluster = find_closest_cluster(points[i], clusters, MAX_CLUSTERS);
    add_point_to_cluster(closest_cluster, points[i]);
  }

  // Update cluster centroids
  update_cluster_centroids(clusters, MAX_CLUSTERS);

  // Print clusters
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    printf("Cluster %d:\n", i);
    printf("  Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
    printf("  Num points: %d\n", clusters[i].num_points);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("    (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
  }

  return 0;
}