//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_CLUSTERS 3
#define MAX_DATA_POINTS 100
#define MAX_DIMENSIONS 10

typedef struct {
  int id;
  double data[MAX_DIMENSIONS];
} DataPoint;

typedef struct {
  int id;
  double center[MAX_DIMENSIONS];
  int num_points;
  DataPoint* points[MAX_DATA_POINTS];
} Cluster;

void print_data_point(DataPoint* point) {
  printf("Data point %d: ", point->id);
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    printf("%f ", point->data[i]);
  }
  printf("\n");
}

void print_cluster(Cluster* cluster) {
  printf("Cluster %d: ", cluster->id);
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    printf("%f ", cluster->center[i]);
  }
  printf("\n");
  for (int i = 0; i < cluster->num_points; i++) {
    print_data_point(cluster->points[i]);
  }
}

void calculate_center(Cluster* cluster) {
  double sum[MAX_DIMENSIONS] = {0};
  for (int i = 0; i < cluster->num_points; i++) {
    DataPoint* point = cluster->points[i];
    for (int j = 0; j < MAX_DIMENSIONS; j++) {
      sum[j] += point->data[j];
    }
  }
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    cluster->center[i] = sum[i] / cluster->num_points;
  }
}

void assign_to_cluster(DataPoint* point, Cluster* cluster) {
  double distance = 0;
  for (int i = 0; i < MAX_DIMENSIONS; i++) {
    distance += pow(point->data[i] - cluster->center[i], 2);
  }
  distance = sqrt(distance);
  if (distance < 1) {
    cluster->num_points++;
    cluster->points[cluster->num_points - 1] = point;
  }
}

void run_kmeans(DataPoint* points[], int num_points, int num_clusters) {
  Cluster clusters[num_clusters];
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].id = i;
    clusters[i].num_points = 0;
  }
  for (int i = 0; i < num_points; i++) {
    double min_distance = INFINITY;
    Cluster* cluster = NULL;
    for (int j = 0; j < num_clusters; j++) {
      double distance = 0;
      for (int k = 0; k < MAX_DIMENSIONS; k++) {
        distance += pow(points[i]->data[k] - clusters[j].center[k], 2);
      }
      distance = sqrt(distance);
      if (distance < min_distance) {
        min_distance = distance;
        cluster = &clusters[j];
      }
    }
    assign_to_cluster(points[i], cluster);
  }
  for (int i = 0; i < num_clusters; i++) {
    calculate_center(&clusters[i]);
  }
  for (int i = 0; i < num_clusters; i++) {
    print_cluster(&clusters[i]);
  }
}

int main() {
  DataPoint points[MAX_DATA_POINTS] = {
    {1, {1, 1, 1, 1, 1}},
    {2, {2, 2, 2, 2, 2}},
    {3, {3, 3, 3, 3, 3}},
    {4, {4, 4, 4, 4, 4}},
    {5, {5, 5, 5, 5, 5}},
    {6, {6, 6, 6, 6, 6}},
    {7, {7, 7, 7, 7, 7}},
    {8, {8, 8, 8, 8, 8}},
    {9, {9, 9, 9, 9, 9}},
    {10, {10, 10, 10, 10, 10}},
  };
  int num_points = 10;
  int num_clusters = 3;
  run_kmeans(points, num_points, num_clusters);
  return 0;
}