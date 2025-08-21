//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARTS 100
#define MAX_SPEED 10
#define MIN_SPEED 1

typedef struct {
  int x;
  int y;
  int speed;
  int direction; // 0 = north, 1 = east, 2 = south, 3 = west
} cart;

void init_carts(cart *carts, int num_carts) {
  for (int i = 0; i < num_carts; i++) {
    carts[i].x = rand() % 100;
    carts[i].y = rand() % 100;
    carts[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    carts[i].direction = rand() % 4;
  }
}

void move_carts(cart *carts, int num_carts) {
  for (int i = 0; i < num_carts; i++) {
    switch (carts[i].direction) {
      case 0: // north
        carts[i].y -= carts[i].speed;
        break;
      case 1: // east
        carts[i].x += carts[i].speed;
        break;
      case 2: // south
        carts[i].y += carts[i].speed;
        break;
      case 3: // west
        carts[i].x -= carts[i].speed;
        break;
    }
  }
}

void draw_carts(cart *carts, int num_carts) {
  for (int i = 0; i < num_carts; i++) {
    printf("Cart %d: (%d, %d)\n", i, carts[i].x, carts[i].y);
  }
}

int main() {
  srand(time(NULL));

  cart carts[MAX_CARTS];
  int num_carts = 10;

  init_carts(carts, num_carts);

  for (int i = 0; i < 100; i++) {
    move_carts(carts, num_carts);
    draw_carts(carts, num_carts);
  }

  return 0;
}