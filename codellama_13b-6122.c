//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIMENSION 10
#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
  int id;
  int dimension;
  int point[MAX_DIMENSION];
} Point;

typedef struct {
  int id;
  int centroid[MAX_DIMENSION];
  int size;
  Point points[MAX_POINTS];
} Cluster;

void init_points(Point *points, int n) {
  for (int i = 0; i < n; i++) {
    points[i].id = i;
    points[i].dimension = MAX_DIMENSION;
    for (int j = 0; j < MAX_DIMENSION; j++) {
      points[i].point[j] = rand() % 100;
    }
  }
}

void init_clusters(Cluster *clusters, int n) {
  for (int i = 0; i < n; i++) {
    clusters[i].id = i;
    clusters[i].size = 0;
    for (int j = 0; j < MAX_DIMENSION; j++) {
      clusters[i].centroid[j] = 0;
    }
  }
}

void calculate_centroids(Cluster *clusters, Point *points, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < MAX_DIMENSION; j++) {
      clusters[i].centroid[j] += points[i].point[j];
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < MAX_DIMENSION; j++) {
      clusters[i].centroid[j] /= clusters[i].size;
    }
  }
}

void cluster_points(Cluster *clusters, Point *points, int n) {
  for (int i = 0; i < n; i++) {
    int cluster_id = 0;
    for (int j = 1; j < MAX_CLUSTERS; j++) {
      if (clusters[j].size > clusters[cluster_id].size) {
        cluster_id = j;
      }
    }
    clusters[cluster_id].points[clusters[cluster_id].size] = points[i];
    clusters[cluster_id].size++;
  }
}

void print_clusters(Cluster *clusters, int n) {
  for (int i = 0; i < n; i++) {
    printf("Cluster %d: ", i);
    for (int j = 0; j < clusters[i].size; j++) {
      printf("%d ", clusters[i].points[j].id);
    }
    printf("\n");
  }
}

int main() {
  Point points[MAX_POINTS];
  Cluster clusters[MAX_CLUSTERS];
  int n = 10;
  int k = 3;

  init_points(points, n);
  init_clusters(clusters, k);
  calculate_centroids(clusters, points, n);
  cluster_points(clusters, points, n);
  print_clusters(clusters, k);

  return 0;
}