//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: retro
/* Retro C Clustering Algorithm Implementation */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  float x;
  float y;
} Point;

typedef struct {
  Point* points;
  int num_points;
} Cluster;

int main() {
  // Input data
  Point points[] = {
    {1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0},
    {7.0, 8.0}, {9.0, 10.0}, {11.0, 12.0}
  };
  int num_points = sizeof(points) / sizeof(Point);

  // Initialize clusters
  Cluster clusters[2];
  for (int i = 0; i < 2; i++) {
    clusters[i].points = malloc(sizeof(Point) * num_points);
    clusters[i].num_points = 0;
  }

  // Assign points to clusters
  for (int i = 0; i < num_points; i++) {
    float distance1 = sqrt(pow(points[i].x - clusters[0].points[0].x, 2) + pow(points[i].y - clusters[0].points[0].y, 2));
    float distance2 = sqrt(pow(points[i].x - clusters[1].points[0].x, 2) + pow(points[i].y - clusters[1].points[0].y, 2));

    if (distance1 < distance2) {
      clusters[0].points[clusters[0].num_points++] = points[i];
    } else {
      clusters[1].points[clusters[1].num_points++] = points[i];
    }
  }

  // Print clusters
  for (int i = 0; i < 2; i++) {
    printf("Cluster %d:\n", i + 1);
    for (int j = 0; j < clusters[i].num_points; j++) {
      printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
    }
    printf("\n");
  }

  // Free memory
  for (int i = 0; i < 2; i++) {
    free(clusters[i].points);
  }

  return 0;
}