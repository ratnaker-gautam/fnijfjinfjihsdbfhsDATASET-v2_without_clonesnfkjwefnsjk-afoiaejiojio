//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

// Declare the point structure
typedef struct {
  double x;
  double y;
} point;

// Declare the cluster structure
typedef struct {
  point centroid;
  int num_points;
  point points[MAX_POINTS];
} cluster;

// Function to initialize the points
void initialize_points(point points[], int num_points) {
  for (int i = 0; i < num_points; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }
}

// Function to initialize the clusters
void initialize_clusters(cluster clusters[], int num_clusters, point points[], int num_points) {
  for (int i = 0; i < num_clusters; i++) {
    clusters[i].centroid.x = points[rand() % num_points].x;
    clusters[i].centroid.y = points[rand() % num_points].y;
    clusters[i].num_points = 0;
  }
}

// Function to assign points to clusters
void assign_points_to_clusters(cluster clusters[], int num_clusters, point points[], int num_points) {
  for (int i = 0; i < num_points; i++) {
    double min_distance = -1;
    int closest_cluster = -1;
    for (int j = 0; j < num_clusters; j++) {
      double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
      if (min_distance == -1 || distance < min_distance) {
        min_distance = distance;
        closest_cluster = j;
      }
    }
    clusters[closest_cluster].points[clusters[closest_cluster].num_points] = points[i];
    clusters[closest_cluster].num_points++;
  }
}

// Function to update the centroids of the clusters
void update_centroids(cluster clusters[], int num_clusters) {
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

// Function to print the clusters
void print_clusters(cluster clusters[], int num_clusters) {
  for (int i = 0; i < num_clusters; i++) {
    printf("Cluster %d:\n", i);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }
}

// Main function
int main(void) {
  // Initialize the points
  point points[MAX_POINTS];
  int num_points = 100;
  initialize_points(points, num_points);

  // Initialize the clusters
  cluster clusters[MAX_CLUSTERS];
  int num_clusters = 3;
  initialize_clusters(clusters, num_clusters, points, num_points);

  // Assign points to clusters
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    assign_points_to_clusters(clusters, num_clusters, points, num_points);
    update_centroids(clusters, num_clusters);
  }

  // Print the clusters
  print_clusters(clusters, num_clusters);

  return 0;
}