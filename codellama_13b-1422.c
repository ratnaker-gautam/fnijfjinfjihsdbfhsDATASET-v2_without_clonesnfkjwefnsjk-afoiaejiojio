//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: immersive
// Immersive Fractal Generation in C

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_ITER 100
#define MIN_DIST 2.0
#define MAX_DIST 4.0

// Struct to hold the coordinates of a point
typedef struct {
  double x, y;
} point_t;

// Function to calculate the distance between two points
double distance(point_t p1, point_t p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// Function to calculate the next point in the fractal
point_t fractal(point_t p, double x, double y) {
  double angle = atan2(y, x);
  double dist = distance(p, (point_t){x, y});
  if (dist < MIN_DIST) {
    return (point_t){0, 0};
  } else if (dist > MAX_DIST) {
    return (point_t){x, y};
  }
  double new_x = p.x + cos(angle) * dist;
  double new_y = p.y + sin(angle) * dist;
  return (point_t){new_x, new_y};
}

// Main function to generate the fractal
int main(void) {
  point_t p = {0.0, 0.0};
  int iter = 0;
  char str[100];
  while (iter < MAX_ITER) {
    scanf("%s", str);
    if (strcmp(str, "x") == 0) {
      break;
    }
    double x, y;
    sscanf(str, "%lf,%lf", &x, &y);
    p = fractal(p, x, y);
    iter++;
  }
  printf("Fractal generated with %d iterations\n", iter);
  return 0;
}