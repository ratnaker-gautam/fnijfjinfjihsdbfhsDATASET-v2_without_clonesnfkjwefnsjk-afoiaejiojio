//Code Llama-13B DATASET v1.0 Category: Robot movement control ; Style: Claude Shannon
/*
 * C Robot Movement Control Example Program
 * Written in Claude Shannon style
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

struct robot {
  int x;
  int y;
  int dir;
};

void move_robot(struct robot *r) {
  switch (r->dir) {
    case 0:
      r->y++;
      break;
    case 1:
      r->x++;
      break;
    case 2:
      r->y--;
      break;
    case 3:
      r->x--;
      break;
  }
}

void turn_robot(struct robot *r, int turn) {
  r->dir = (r->dir + turn) % 4;
}

void print_robot(struct robot *r) {
  printf("Robot at (%d, %d) facing %s\n", r->x, r->y, (r->dir == 0) ? "North" : (r->dir == 1) ? "East" : (r->dir == 2) ? "South" : "West");
}

int main() {
  struct robot r;
  r.x = 0;
  r.y = 0;
  r.dir = 0;

  srand(time(NULL));

  for (int i = 0; i < 100; i++) {
    move_robot(&r);
    turn_robot(&r, rand() % 4 - 2);
    print_robot(&r);
  }

  return 0;
}