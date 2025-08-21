//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))

typedef struct {
  int x, y, angle;
} pos_t;

pos_t pos;

void move_forward(int d) {
  pos.x += d * cos(pos.angle * M_PI / 180);
  pos.y += d * sin(pos.angle * M_PI / 180);
}

void turn_left(int a) {
  pos.angle += a;
  pos.angle %= 360;
}

void turn_right(int a) {
  pos.angle -= a;
  pos.angle %= 360;
}

void print_pos() {
  printf("x: %d, y: %d, angle: %d\n", pos.x, pos.y, pos.angle);
}

int main() {
  srand(time(NULL));

  pos.x = 0;
  pos.y = 0;
  pos.angle = 0;

  for (int i = 0; i < 100; i++) {
    int action = rand() % 4;
    switch (action) {
      case 0:
        move_forward(5);
        break;
      case 1:
        turn_left(45);
        break;
      case 2:
        turn_right(45);
        break;
      case 3:
        break;
    }
    print_pos();
  }

  return 0;
}