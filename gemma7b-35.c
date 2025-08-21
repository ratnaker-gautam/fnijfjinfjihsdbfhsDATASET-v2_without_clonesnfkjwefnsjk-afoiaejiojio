//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void cluster_surreal(int **arr, int n, int k) {
  int i, j, d, c, p, q;
  double **dist_mat, **w_mat, **centroids;

  // Create distance matrix
  dist_mat = (double**)malloc(n * sizeof(double*));
  for (i = 0; i < n; i++) {
    dist_mat[i] = (double*)malloc(n * sizeof(double));
    for (j = 0; j < n; j++) {
      dist_mat[i][j] = sqrt(pow(arr[i][0] - arr[j][0], 2) + pow(arr[i][1] - arr[j][1], 2));
    }
  }

  // Create weights matrix
  w_mat = (double**)malloc(n * sizeof(double*));
  for (i = 0; i < n; i++) {
    w_mat[i] = (double*)malloc(n * sizeof(double));
    for (j = 0; j < n; j++) {
      w_mat[i][j] = 1 / dist_mat[i][j];
    }
  }

  // Calculate centroids
  centroids = (double**)malloc(k * sizeof(double*));
  for (i = 0; i < k; i++) {
    centroids[i] = (double*)malloc(2 * sizeof(double));
  }
  for (i = 0; i < k; i++) {
    for (j = 0; j < 2; j++) {
      centroids[i][j] = 0;
    }
  }
  for (i = 0; i < n; i++) {
    for (j = 0; j < k; j++) {
      for (d = 0; d < 2; d++) {
        centroids[j][d] += w_mat[i][j] * arr[i][d];
      }
    }
  }

  // Assign clusters
  for (i = 0; i < n; i++) {
    c = -1;
    for (j = 0; j < k; j++) {
      if (dist_mat[i][j] < dist_mat[i][c]) {
        c = j;
      }
    }
    arr[i][2] = c;
  }
}

int main() {
  int n, k, i, j, **arr;

  // Read number of data points and clusters
  scanf("Enter number of data points: ", &n);
  scanf("Enter number of clusters: ", &k);

  // Allocate memory for data points
  arr = (int**)malloc(n * sizeof(int*));
  for (i = 0; i < n; i++) {
    arr[i] = (int*)malloc(2 * sizeof(int));
  }

  // Read data points
  for (i = 0; i < n; i++) {
    scanf("Enter data point %d (x, y): ", arr[i][0], arr[i][1]);
  }

  // Cluster data points
  cluster_surreal(arr, n, k);

  // Print cluster assignments
  for (i = 0; i < n; i++) {
    printf("Data point %d is assigned to cluster %d\n", arr[i][0], arr[i][2]);
  }

  return 0;
}