//Code Llama-13B DATASET v1.0 Category: Geometric algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <assert.h>

#define MAX_SIZE 10000

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point p1;
  Point p2;
} Line;

typedef struct {
  int n;
  Point* points;
} Polygon;

int is_point_in_polygon(Point p, Polygon poly) {
  int result = 0;
  int i, j;
  for (i = 0, j = poly.n - 1; i < poly.n; j = i++) {
    if (((poly.points[i].y > p.y) != (poly.points[j].y > p.y)) &&
        (p.x < (poly.points[j].x - poly.points[i].x) * (p.y - poly.points[i].y) / (poly.points[j].y - poly.points[i].y) + poly.points[i].x))
      result = !result;
  }
  return result;
}

int main() {
  Point points[] = {
    {1, 1},
    {3, 2},
    {4, 3},
    {6, 4},
    {7, 5},
    {3, 6},
    {8, 7},
    {5, 8},
    {2, 5},
    {1, 4}
  };
  Polygon poly = {
    .n = sizeof(points) / sizeof(points[0]),
    .points = points
  };
  Point test_point = {
    .x = 4,
    .y = 4
  };
  int result = is_point_in_polygon(test_point, poly);
  printf("Point (%d, %d) is%sin polygon\n", test_point.x, test_point.y, result ? "" : " not");
  return 0;
}