//LLAMA2-13B DATASET v1.0 Category: Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

int main() {
  int n = 10; // number of points to draw
  int x[n], y[n]; // coordinates of points
  int i; // loop counter

  // generate random coordinates
  for (i = 0; i < n; i++) {
    x[i] = rand() % 100 - 50;
    y[i] = rand() % 100 - 50;
  }

  // draw a circle
  for (i = 0; i < n; i++) {
    printf("(%.2f, %.2f) ", x[i], y[i]);
  }

  // draw a line
  for (i = 0; i < n; i++) {
    printf("--");
  }

  // draw a polygon
  for (i = 0; i < n; i++) {
    printf("(%.2f, %.2f)", x[i], y[i]);
    if (i != n - 1) {
      printf("--");
    }
  }

  // draw a star
  for (i = 0; i < n; i++) {
    printf("(%.2f, %.2f)", x[i], y[i]);
    if (i != 0 && i != n - 1) {
      printf("--");
    }
  }

  // draw a heart
  for (i = 0; i < n; i++) {
    if (i % 2 == 0) {
      printf("(%.2f, %.2f)", x[i], y[i]);
    } else {
      printf("(%.2f, %.2f)--", x[i], y[i]);
    }
  }

  // draw a smiley face
  for (i = 0; i < n; i++) {
    if (i % 2 == 0) {
      printf("(%.2f, %.2f)", x[i], y[i]);
    } else {
      printf("(%.2f, %.2f)--", x[i], y[i]);
    }
    if (i == n - 1) {
      printf("    /_/\n");
    } else {
      printf("   /   \\");
    }
  }

  return 0;
}