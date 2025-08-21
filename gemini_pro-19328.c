//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100
#define CELLSIZE 0.01

// Create a 2D histogram
double *create_histogram(int n, double *data) {
  double *histogram = calloc(n * n, sizeof(double));
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      int index = i * n + j;
      histogram[index] = exp(-pow(data[i] - data[j], 2) / (2 * CELLSIZE * CELLSIZE));
    }
  }
  return histogram;
}

// Find the clusters in the histogram
int *cluster_histogram(double *histogram, int n) {
  int *clusters = calloc(n, sizeof(int));
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      int index = i * n + j;
      if (histogram[index] > 0.5) {
        clusters[i] = 1;
        clusters[j] = 1;
      }
    }
  }
  return clusters;
}

// Print the clusters
void print_clusters(int *clusters, int n) {
  for (int i = 0; i < n; i++) {
    printf("Cluster %d: ", i);
    for (int j = 0; j < n; j++) {
      if (clusters[j] == i) {
        printf("%d ", j);
      }
    }
    printf("\n");
  }
}

int main() {
  // Generate some random data
  double data[N];
  for (int i = 0; i < N; i++) {
    data[i] = rand() / (double)RAND_MAX;
  }

  // Create a histogram of the data
  double *histogram = create_histogram(N, data);

  // Find the clusters in the histogram
  int *clusters = cluster_histogram(histogram, N);

  // Print the clusters
  print_clusters(clusters, N);

  return 0;
}