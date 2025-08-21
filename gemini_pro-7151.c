//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of points and the number of clusters
#define NUM_POINTS 100
#define NUM_CLUSTERS 3

// Define the data structure for a point
typedef struct {
  double x;
  double y;
} point;

// Define the data structure for a cluster
typedef struct {
  point centroid;
  int num_points;
  point* points;
} cluster;

// Function to initialize the points
void initialize_points(point* points) {
  for (int i = 0; i < NUM_POINTS; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }
}

// Function to initialize the clusters
void initialize_clusters(cluster* clusters) {
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    clusters[i].centroid.x = rand() % 100;
    clusters[i].centroid.y = rand() % 100;
    clusters[i].num_points = 0;
    clusters[i].points = malloc(NUM_POINTS * sizeof(point));
  }
}

// Function to assign points to clusters
void assign_points_to_clusters(point* points, cluster* clusters) {
  for (int i = 0; i < NUM_POINTS; i++) {
    double min_distance = INFINITY;
    int min_cluster = -1;
    for (int j = 0; j < NUM_CLUSTERS; j++) {
      double distance = sqrt(pow(points[i].x - clusters[j].centroid.x, 2) + pow(points[i].y - clusters[j].centroid.y, 2));
      if (distance < min_distance) {
        min_distance = distance;
        min_cluster = j;
      }
    }
    clusters[min_cluster].points[clusters[min_cluster].num_points++] = points[i];
  }
}

// Function to update the centroids of the clusters
void update_centroids(cluster* clusters) {
  for (int i = 0; i < NUM_CLUSTERS; i++) {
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

// Function to print the points and the clusters
void print_points_and_clusters(point* points, cluster* clusters) {
  for (int i = 0; i < NUM_POINTS; i++) {
    printf("Point %d: (%f, %f)\n", i, points[i].x, points[i].y);
  }
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    printf("Cluster %d: (%f, %f)\n", i, clusters[i].centroid.x, clusters[i].centroid.y);
  }
}

// Main function
int main() {
  // Initialize the points
  point points[NUM_POINTS];
  initialize_points(points);

  // Initialize the clusters
  cluster clusters[NUM_CLUSTERS];
  initialize_clusters(clusters);

  // Assign points to clusters
  assign_points_to_clusters(points, clusters);

  // Update the centroids of the clusters
  update_centroids(clusters);

  // Print the points and the clusters
  print_points_and_clusters(points, clusters);

  return 0;
}