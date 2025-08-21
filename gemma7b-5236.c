//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct Point {
  int x;
  int y;
} Point;

Point calculate_destination(Point current, int x, int y) {
  Point destination;
  destination.x = current.x + x;
  destination.y = current.y + y;
  return destination;
}

void draw_map(Point current, Point destination) {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == current.x && y == current.y) {
        printf("P");
      } else if (x == destination.x && y == destination.y) {
        printf("D");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  Point current;
  current.x = 2;
  current.y = 3;

  Point destination;
  destination.x = 5;
  destination.y = 7;

  draw_map(current, destination);

  Point next_point = calculate_destination(current, 2, 3);
  draw_map(current, next_point);

  return 0;
}