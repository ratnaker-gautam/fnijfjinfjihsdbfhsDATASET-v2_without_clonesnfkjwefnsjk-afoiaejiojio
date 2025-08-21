//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

typedef enum {
  LEFT, RIGHT, STRAIGHT, U_TURN
} Direction;

typedef struct {
  int x;
  int y;
  Direction dir;
  int speed;
} Car;

int main() {
  int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
  Car a[100];
  for (i = 0; i < 100; i++) {
    a[i].x = rand() % 100;
    a[i].y = rand() % 100;
    a[i].dir = rand() % 4;
    a[i].speed = rand() % 10;
  }
  while (1) {
    for (i = 0; i < 100; i++) {
      for (j = i + 1; j < 100; j++) {
        if (a[i].x == a[j].x && a[i].y == a[j].y) {
          if (a[i].dir == a[j].dir) {
            a[i].speed -= 1;
            a[j].speed -= 1;
          } else {
            a[i].dir = rand() % 4;
            a[j].dir = rand() % 4;
          }
        }
      }
      switch (a[i].dir) {
        case LEFT:
          a[i].x -= a[i].speed;
          break;
        case RIGHT:
          a[i].x += a[i].speed;
          break;
        case STRAIGHT:
          a[i].y += a[i].speed;
          break;
        case U_TURN:
          a[i].dir = rand() % 4;
          break;
      }
      if (a[i].x < 0 || a[i].x > 100 || a[i].y < 0 || a[i].y > 100) {
        a[i].dir = rand() % 4;
      }
    }
  }
  return 0;
}