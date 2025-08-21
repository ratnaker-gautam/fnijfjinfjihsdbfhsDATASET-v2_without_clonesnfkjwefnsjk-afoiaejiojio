//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void main() {
  int i, j, k, n, m, **a, **b, **c, centroid[MAX], cluster[MAX], total = 0;

  printf("Enter the number of clusters:");
  scanf("%d", &n);

  a = (int *)malloc(n * sizeof(int));
  b = (int *)malloc(n * sizeof(int));
  c = (int *)malloc(n * sizeof(int));

  printf("Enter the number of elements:");
  scanf("%d", &m);

  c = (int *)malloc(m * sizeof(int));

  printf("Enter the elements:");
  for (i = 0; i < m; i++) {
    scanf("%d", &c[i]);
  }

  for (i = 0; i < n; i++) {
    centroid[i] = 0;
  }

  for (i = 0; i < m; i++) {
    int minDistance = MAX;
    for (j = 0; j < n; j++) {
      int distance = abs(c[i] - centroid[j]);
      if (distance < minDistance) {
        minDistance = distance;
        cluster[i] = j;
      }
    }
    centroid[cluster[i]] += c[i];
  }

  for (i = 0; i < n; i++) {
    printf("Cluster %d:", i + 1);
    for (j = 0; j < m; j++) {
      if (cluster[j] == i) {
        printf(", %d", c[j]);
      }
    }
    printf("\n");
  }

  total = 0;
  for (i = 0; i < n; i++) {
    total += centroid[i];
  }
  printf("Total sum of centroids: %d", total);

  free(a);
  free(b);
  free(c);

  return 0;
}