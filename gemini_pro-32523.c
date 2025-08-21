//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Romeo and Juliet's houses
typedef struct {
  double x;
  double y;
} point;

// Distance between two points
double distance(point a, point b) {
  return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Check if two line segments intersect
int intersect(point a, point b, point c, point d) {
  double det = (a.x - b.x) * (c.y - d.y) - (a.y - b.y) * (c.x - d.x);
  if (det == 0) {
    return 0; // Parallel
  }
  double s = ((a.x - c.x) * (c.y - d.y) - (a.y - c.y) * (c.x - d.x)) / det;
  double t = ((a.x - b.x) * (a.y - c.y) - (a.y - b.y) * (a.x - c.x)) / det;
  return 0 <= s && s <= 1 && 0 <= t && t <= 1; // Intersect
}

int main() {
  // Initialize Romeo and Juliet's houses
  point romeo = {1, 1};
  point juliet = {5, 5};

  // Initialize the obstacles
  point obstacle1 = {2, 3};
  point obstacle2 = {3, 4};

  // Check if Romeo and Juliet can meet without crossing any obstacles
  int clear = 1;
  if (intersect(romeo, juliet, obstacle1, obstacle2)) {
    clear = 0;
  }

  // Print the result
  if (clear) {
    printf("Romeo and Juliet can meet without crossing any obstacles.\n");
  } else {
    printf("Romeo and Juliet cannot meet without crossing any obstacles.\n");
  }

  return 0;
}