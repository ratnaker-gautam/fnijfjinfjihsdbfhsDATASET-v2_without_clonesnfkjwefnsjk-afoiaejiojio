//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACK 3

void draw_car(int x, int y) {
  printf("(");
  for (int i = 0; i < x; i++) {
    printf(" ");
  }
  printf("O");
  for (int i = 0; i < y; i++) {
    printf(" ");
  }
  printf(")\n");
}

int main() {
  int x = 0;
  int y = 0;
  int direction = FORWARD;

  srand(time(NULL));

  while (1) {
    switch (direction) {
      case LEFT:
        x--;
        break;
      case RIGHT:
        x++;
        break;
      case FORWARD:
        y++;
        break;
      case BACK:
        y--;
        break;
    }

    draw_car(x, y);

    if (rand() % 2 == 0) {
      direction = (direction + 1) % 4;
    }

    sleep(0.1);
  }

  return 0;
}