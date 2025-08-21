//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define a data point
typedef struct {
  double x;
  double y;
} Point;

// Define a cluster
typedef struct {
  Point centroid;
  int num_points;
  Point* points;
} Cluster;

// Define the maximum number of clusters
#define MAX_CLUSTERS 10

// Define the maximum number of data points
#define MAX_POINTS 100

// Define the minimum number of points in a cluster
#define MIN_CLUSTER_SIZE 3

// Function to calculate the distance between two points
double distance(Point a, Point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to create a new cluster
Cluster* create_cluster(Point centroid, int num_points, Point* points) {
  Cluster* cluster = malloc(sizeof(Cluster));
  cluster->centroid = centroid;
  cluster->num_points = num_points;
  cluster->points = points;
  return cluster;
}

// Function to destroy a cluster
void destroy_cluster(Cluster* cluster) {
  free(cluster->points);
  free(cluster);
}

// Function to cluster the data points
Cluster** cluster(Point* points, int num_points) {
  // Initialize the clusters
  Cluster** clusters = malloc(sizeof(Cluster*) * MAX_CLUSTERS);
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    clusters[i] = NULL;
  }

  // Initialize the centroids
  Point* centroids = malloc(sizeof(Point) * MAX_CLUSTERS);
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    centroids[i].x = rand() % 100;
    centroids[i].y = rand() % 100;
  }

  // Iterate until the clusters are stable
  int stable = 0;
  while (!stable) {
    // Assign each point to the closest centroid
    for (int i = 0; i < num_points; i++) {
      double min_distance = 1000000;
      int closest_cluster = -1;
      for (int j = 0; j < MAX_CLUSTERS; j++) {
        double distance_to_centroid = distance(points[i], centroids[j]);
        if (distance_to_centroid < min_distance) {
          min_distance = distance_to_centroid;
          closest_cluster = j;
        }
      }

      if (closest_cluster == -1) {
        printf("Error: no closest cluster found for point %d\n", i);
        exit(1);
      }

      clusters[closest_cluster]->points[clusters[closest_cluster]->num_points] = points[i];
      clusters[closest_cluster]->num_points++;
    }

    // Recalculate the centroids
    for (int i = 0; i < MAX_CLUSTERS; i++) {
      double sum_x = 0;
      double sum_y = 0;
      for (int j = 0; j < clusters[i]->num_points; j++) {
        sum_x += clusters[i]->points[j].x;
        sum_y += clusters[i]->points[j].y;
      }

      centroids[i].x = sum_x / clusters[i]->num_points;
      centroids[i].y = sum_y / clusters[i]->num_points;
    }

    // Check if the clusters are stable
    stable = 1;
    for (int i = 0; i < MAX_CLUSTERS; i++) {
      if (clusters[i]->num_points < MIN_CLUSTER_SIZE) {
        stable = 0;
        break;
      }
    }
  }

  // Free the centroids
  free(centroids);

  // Return the clusters
  return clusters;
}

// Function to print the clusters
void print_clusters(Cluster** clusters) {
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    if (clusters[i] != NULL) {
      printf("Cluster %d:\n", i);
      for (int j = 0; j < clusters[i]->num_points; j++) {
        printf("  (%f, %f)\n", clusters[i]->points[j].x, clusters[i]->points[j].y);
      }
    }
  }
}

// Function to free the clusters
void free_clusters(Cluster** clusters) {
  for (int i = 0; i < MAX_CLUSTERS; i++) {
    if (clusters[i] != NULL) {
      destroy_cluster(clusters[i]);
    }
  }

  free(clusters);
}

// Main function
int main() {
  // Create the data points
  Point points[MAX_POINTS];
  for (int i = 0; i < MAX_POINTS; i++) {
    points[i].x = rand() % 100;
    points[i].y = rand() % 100;
  }

  // Cluster the data points
  Cluster** clusters = cluster(points, MAX_POINTS);

  // Print the clusters
  print_clusters(clusters);

  // Free the clusters
  free_clusters(clusters);

  return 0;
}