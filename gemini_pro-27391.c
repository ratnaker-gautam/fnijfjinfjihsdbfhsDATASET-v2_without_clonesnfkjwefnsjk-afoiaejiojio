//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// A struct to represent a data point
typedef struct {
  double x;
  double y;
} DataPoint;

// A function to calculate the distance between two data points
double distance(DataPoint a, DataPoint b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// A function to find the closest pair of points in a set of data points
DataPoint* closest_pair(DataPoint* points, int n) {
  // Initialize the closest pair to the first two points
  DataPoint* closest = malloc(sizeof(DataPoint) * 2);
  closest[0] = points[0];
  closest[1] = points[1];

  // Iterate over all pairs of points
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      // Calculate the distance between the two points
      double dist = distance(points[i], points[j]);

      // If the distance is less than the current closest pair, update the closest pair
      if (dist < distance(closest[0], closest[1])) {
        closest[0] = points[i];
        closest[1] = points[j];
      }
    }
  }

  // Return the closest pair
  return closest;
}

// A function to print a set of data points
void print_points(DataPoint* points, int n) {
  for (int i = 0; i < n; i++) {
    printf("(%f, %f)\n", points[i].x, points[i].y);
  }
}

int main() {
  // Create a set of data points
  DataPoint points[] = {
    {1.0, 2.0},
    {3.0, 4.0},
    {5.0, 6.0},
    {7.0, 8.0},
    {9.0, 10.0}
  };

  // Find the closest pair of points
  DataPoint* closest = closest_pair(points, 5);

  // Print the closest pair
  printf("The closest pair of points is:\n");
  print_points(closest, 2);

  return 0;
}